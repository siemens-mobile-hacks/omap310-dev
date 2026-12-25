#include "device.h"

#include <console.h>
#include <stddef.h>
#include <pmic/D0951BA.h>
#include <stdio.h>
#include <stopwatch.h>
#include <string.h>

#include "test.h"

/* SPRU677 section 14: the setup FIFO takes the first 8 bytes of the endpoint RAM, so EP0 starts at pointer 1. */
#define EP0_PTR					1
#define PTR_UNIT				8
#define EP_PTR(n)				(EP0_PTR + ((EP0_BYTES + ((n) - 1) * BULK_BYTES) / PTR_UNIT))
#define BULK_CONFIG(n)			(USB_FUNC_EP_RX_EPn_RX_Valid | USB_FUNC_EP_RX_EPn_RX_Size_BYTES_64 | EP_PTR(n))
#define ENDPOINTS				4
#define ENUMERATION_TIMEOUT_MS	10000
#define ANSWER_TIMEOUT_MS		5000
#define I2C_TIMEOUT_US			5000
/* SPRU681B sections 2.7.12 and 2.7.13: 54 + 6 low and high ICLK periods of 12 MHz give 100 kHz. */
#define I2C_SCL_TIME			54
/* USB 1.1 Tables 9-8 and 9-10: a self-powered configuration (bit 7 is reserved as 1) and bulk endpoints. */
#define USB_CONFIG_SELF_POWERED	0xC0
#define USB_ENDPOINT_BULK		2
#define USB_CLASS_VENDOR		0xFF
#define ANSWER_OK				'K'
#define OUTPUT_END				0

/* USB 1.1 Table 9-7. */
struct usb_device_descriptor {
	uint8_t bLength;
	uint8_t bDescriptorType;
	uint16_t bcdUSB;
	uint8_t bDeviceClass;
	uint8_t bDeviceSubClass;
	uint8_t bDeviceProtocol;
	uint8_t bMaxPacketSize0;
	uint16_t idVendor;
	uint16_t idProduct;
	uint16_t bcdDevice;
	uint8_t iManufacturer;
	uint8_t iProduct;
	uint8_t iSerialNumber;
	uint8_t bNumConfigurations;
} __attribute__((packed));
_Static_assert(sizeof(struct usb_device_descriptor) == 18, "USB device descriptor size");

/* USB 1.1 Table 9-9. */
struct usb_interface_descriptor {
	uint8_t bLength;
	uint8_t bDescriptorType;
	uint8_t bInterfaceNumber;
	uint8_t bAlternateSetting;
	uint8_t bNumEndpoints;
	uint8_t bInterfaceClass;
	uint8_t bInterfaceSubClass;
	uint8_t bInterfaceProtocol;
	uint8_t iInterface;
} __attribute__((packed));
_Static_assert(sizeof(struct usb_interface_descriptor) == 9, "USB interface descriptor size");

/* USB 1.1 Table 9-10. */
struct usb_endpoint_descriptor {
	uint8_t bLength;
	uint8_t bDescriptorType;
	uint8_t bEndpointAddress;
	uint8_t bmAttributes;
	uint16_t wMaxPacketSize;
	uint8_t bInterval;
} __attribute__((packed));
_Static_assert(sizeof(struct usb_endpoint_descriptor) == 7, "USB endpoint descriptor size");

/* USB 1.1 Table 9-8, followed by the interface and its endpoints. */
struct usb_test_configuration {
	uint8_t bLength;
	uint8_t bDescriptorType;
	uint16_t wTotalLength;
	uint8_t bNumInterfaces;
	uint8_t bConfigurationValue;
	uint8_t iConfiguration;
	uint8_t bmAttributes;
	uint8_t bMaxPower;
	struct usb_interface_descriptor interface;
	struct usb_endpoint_descriptor endpoints[ENDPOINTS];
} __attribute__((packed));
_Static_assert(sizeof(struct usb_test_configuration) == 46, "USB test configuration size");

static const struct usb_device_descriptor DEVICE = {
	.bLength = sizeof(struct usb_device_descriptor),
	.bDescriptorType = USB_DT_DEVICE,
	.bcdUSB = 0x0110,
	.bMaxPacketSize0 = EP0_BYTES,
	.idVendor = 0x058B,
	.idProduct = 0x0015,
	.bcdDevice = 0x0310,
	.bNumConfigurations = 1,
};

#define BULK_ENDPOINT(address) \
	{ sizeof(struct usb_endpoint_descriptor), USB_DT_ENDPOINT, (address), USB_ENDPOINT_BULK, BULK_BYTES, 0 }

static const struct usb_test_configuration CONFIGURATION = {
	.bLength = offsetof(struct usb_test_configuration, interface),
	.bDescriptorType = USB_DT_CONFIGURATION,
	.wTotalLength = sizeof(struct usb_test_configuration),
	.bNumInterfaces = 1,
	.bConfigurationValue = 1,
	.bmAttributes = USB_CONFIG_SELF_POWERED,
	.interface = {
		.bLength = sizeof(struct usb_interface_descriptor),
		.bDescriptorType = USB_DT_INTERFACE,
		.bNumEndpoints = ENDPOINTS,
		.bInterfaceClass = USB_CLASS_VENDOR,
	},
	.endpoints = {
		BULK_ENDPOINT(USB_DIR_IN | DATA_IN),
		BULK_ENDPOINT(DATA_OUT),
		BULK_ENDPOINT(USB_DIR_IN | CONSOLE_IN),
		BULK_ENDPOINT(ANSWER_OUT),
	},
};

static uint8_t console_buffer[BULK_BYTES];
static uint32_t console_count;

#ifdef A_USB_ON
/* Sofia POWER1 after power-on, read on the SX1; USB is the supply SOF_VDD_USB of DVDD2. */
#define POWER1_RESET			(D0951BA_POWER1_MEM | D0951BA_POWER1_VIBRA | D0951BA_POWER1_RAM | D0951BA_POWER1_AUX)

/* SX1 firmware: the U-Boot and Linux of SX1_QT_proto.bin switch SOF_VDD_USB with POWER1.USB over I2C. */
static bool sofia_write_power1(uint8_t value) {
	I2C_PSC = 0;
	I2C_SCLL = I2C_SCL_TIME;
	I2C_SCLH = I2C_SCL_TIME;
	I2C_CON = I2C_CON_I2C_EN;
	I2C_IE = I2C_IE_ARDY_IE;
	I2C_SA = D0951BA_I2C_ADDR;
	I2C_CNT = 2;
	I2C_DATA = D0951BA_POWER1 | (value << 8);
	I2C_CON = I2C_CON_I2C_EN | I2C_CON_MST | I2C_CON_STT | I2C_CON_STP | I2C_CON_TRX;

	stopwatch_t start = stopwatch_get();
	while (!(I2C_STAT & I2C_STAT_ARDY)) {
		if (stopwatch_elapsed_us(start) >= I2C_TIMEOUT_US)
			return false;
	}
	bool is_done = (I2C_IV & I2C_IV_INTCODE) == I2C_IV_INTCODE_ARDY;
	I2C_CON = 0;
	I2C_IE = 0;
	return is_done;
}

bool usb_power(bool is_on) {
	GPIO_PIN_CONTROL_REG |= A_USB_ON;
	GPIO_DATA_OUTPUT_REG &= ~A_USB_ON;
	if (is_on) {
		GPIO_DIRECTION_CONTROL_REG &= ~A_USB_ON;
	} else {
		GPIO_DIRECTION_CONTROL_REG |= A_USB_ON;
	}
	return sofia_write_power1(is_on ? (POWER1_RESET | D0951BA_POWER1_USB) : POWER1_RESET);
}
#else
bool usb_power(bool _is_on) {
	return false;
}
#endif

/* SPRU677 section 14, Figures 43 and 44: the endpoints get their RAM before Cfg_Lock. */
void usb_configure(void) {
	USB_FUNC_EP0 = USB_FUNC_EP0_EP0_Size_BYTES_64 | EP0_PTR;
	USB_FUNC_EP_TX(DATA_IN - 1) = BULK_CONFIG(DATA_IN);
	USB_FUNC_EP_RX(DATA_OUT - 1) = BULK_CONFIG(DATA_OUT);
	USB_FUNC_EP_TX(CONSOLE_IN - 1) = BULK_CONFIG(CONSOLE_IN);
	USB_FUNC_EP_RX(ANSWER_OUT - 1) = BULK_CONFIG(ANSWER_OUT);
	USB_FUNC_SYSCON1 = USB_FUNC_SYSCON1_Cfg_Lock;
}

bool usb_wait_irq(uint16_t flag, uint32_t timeout_ms) {
	stopwatch_t start = stopwatch_get();

	while ((USB_FUNC_IRQ_SRC & flag) == 0) {
		if (stopwatch_elapsed_ms(start) >= timeout_ms)
			return false;
	}
	return true;
}

/* Reads the status flags of EP_NUM @ep and deselects it, which ends the handling of its status. */
uint16_t usb_read_status(uint16_t ep) {
	USB_FUNC_EP_NUM = ep;
	uint16_t status = USB_FUNC_STAT_FLG;
	USB_FUNC_EP_NUM = ep & ~USB_FUNC_EP_NUM_EP_Sel;
	return status;
}

/* SPRU677 section 13.5: the local host reads the setup FIFO with Setup_Sel, LSB first. */
bool usb_wait_setup(struct usb_setup *setup) {
	uint16_t words[4];

	if (!usb_wait_irq(USB_FUNC_IRQ_SRC_Setup, USB_TEST_TIMEOUT_MS))
		return false;
	USB_FUNC_EP_NUM = USB_FUNC_EP_NUM_Setup_Sel;
	for (int i = 0; i < 4; i++)
		words[i] = USB_FUNC_DATA;
	USB_FUNC_EP_NUM = 0;
	memcpy(setup, words, sizeof(*setup));
	return true;
}

static void usb_write_fifo(uint16_t ep, const uint8_t *bytes, uint32_t length) {
	USB_FUNC_EP_NUM = ep;
	for (uint32_t i = 0; i + 1 < length; i += 2)
		USB_FUNC_DATA = bytes[i] | (bytes[i + 1] << 8);
	if (length & 1)
		MMIO8(&USB_FUNC_DATA) = bytes[length - 1];
	USB_FUNC_CTRL = USB_FUNC_CTRL_Set_FIFO_En;
	USB_FUNC_EP_NUM = ep & ~USB_FUNC_EP_NUM_EP_Sel;
}

/* SPRU677 section 13.5.4: the data stage of a control read, one EP0 FIFO per IN transaction. */
bool usb_ep0_send(const void *data, uint16_t length) {
	const uint8_t *bytes = data;

	do {
		uint16_t count = length < EP0_BYTES ? length : EP0_BYTES;
		usb_write_fifo(EP_IN(0), bytes, count);
		if (!usb_wait_irq(USB_FUNC_IRQ_SRC_EP0_TX, USB_TEST_TIMEOUT_MS))
			return false;
		USB_FUNC_IRQ_SRC = USB_FUNC_IRQ_SRC_EP0_TX;
		if (!(usb_read_status(EP_IN(0)) & USB_FUNC_STAT_FLG_ACK))
			return false;
		bytes += count;
		length -= count;
	} while (length);
	return true;
}

/* SPRU677 section 13.5.4: the local host completes a control read by enabling the EP0 RX FIFO. */
bool usb_ep0_wait_status_out(void) {
	USB_FUNC_EP_NUM = EP_OUT(0);
	USB_FUNC_CTRL = USB_FUNC_CTRL_Set_FIFO_En;
	USB_FUNC_EP_NUM = 0;
	if (!usb_wait_irq(USB_FUNC_IRQ_SRC_EP0_RX, USB_TEST_TIMEOUT_MS))
		return false;
	USB_FUNC_IRQ_SRC = USB_FUNC_IRQ_SRC_EP0_RX;
	return usb_read_status(EP_OUT(0)) & USB_FUNC_STAT_FLG_ACK;
}

/* SPRU677 section 13.5.3: the local host completes a control write with an empty EP0 TX FIFO. */
bool usb_ep0_ack_in(void) {
	usb_write_fifo(EP_IN(0), NULL, 0);
	if (!usb_wait_irq(USB_FUNC_IRQ_SRC_EP0_TX, USB_TEST_TIMEOUT_MS))
		return false;
	USB_FUNC_IRQ_SRC = USB_FUNC_IRQ_SRC_EP0_TX;
	return usb_read_status(EP_IN(0)) & USB_FUNC_STAT_FLG_ACK;
}

/* SPRU677 section 12.13: the endpoint that EPN_STAT names for the EPn interrupt of one direction. */
static uint32_t usb_endpoint_irq_src(bool is_in) {
	uint16_t status = USB_FUNC_EPN_STAT;

	if (is_in)
		return (status & USB_FUNC_EPN_STAT_EPn_TX_IT_src) >> USB_FUNC_EPN_STAT_EPn_TX_IT_src_SHIFT;
	return (status & USB_FUNC_EPN_STAT_EPn_RX_IT_src) >> USB_FUNC_EPN_STAT_EPn_RX_IT_src_SHIFT;
}

/* The interrupt of a test-protocol endpoint is cleared so that the test endpoints get theirs. */
static void usb_clear_protocol_irq(bool is_in, uint32_t n) {
	uint16_t flag = is_in ? USB_FUNC_IRQ_SRC_EPn_TX : USB_FUNC_IRQ_SRC_EPn_RX;

	if ((USB_FUNC_IRQ_SRC & flag) && usb_endpoint_irq_src(is_in) == n)
		USB_FUNC_IRQ_SRC = flag;
}

/* Waits for the EPn interrupt of endpoint @n and clears the ones of other endpoints. */
bool usb_wait_endpoint(bool is_in, uint32_t n) {
	uint16_t flag = is_in ? USB_FUNC_IRQ_SRC_EPn_TX : USB_FUNC_IRQ_SRC_EPn_RX;

	while (usb_wait_irq(flag, USB_TEST_TIMEOUT_MS)) {
		uint32_t src = usb_endpoint_irq_src(is_in);
		USB_FUNC_IRQ_SRC = flag;
		if (src == n)
			return true;
	}
	return false;
}

/* Clears the pending EPn interrupts of one direction; returns whether endpoint @n had one. */
bool usb_drain_endpoint_irqs(bool is_in, uint32_t n) {
	uint16_t flag = is_in ? USB_FUNC_IRQ_SRC_EPn_TX : USB_FUNC_IRQ_SRC_EPn_RX;
	bool is_seen = false;

	while (USB_FUNC_IRQ_SRC & flag) {
		is_seen |= usb_endpoint_irq_src(is_in) == n;
		USB_FUNC_IRQ_SRC = flag;
	}
	return is_seen;
}

static void usb_console_flush(void) {
	stopwatch_t start = stopwatch_get();

	while (usb_read_status(EP_IN(CONSOLE_IN)) & USB_FUNC_STAT_FLG_FIFO_En) {
		if (stopwatch_elapsed_ms(start) >= USB_TEST_TIMEOUT_MS)
			break;
	}
	usb_clear_protocol_irq(true, CONSOLE_IN);
	usb_write_fifo(EP_IN(CONSOLE_IN), console_buffer, console_count);
	console_count = 0;
}

static void usb_console_write(const void *data, uint32_t size) {
	const uint8_t *bytes = data;

	for (uint32_t i = 0; i < size; i++) {
		console_buffer[console_count++] = bytes[i];
		if (bytes[i] == '\n' || bytes[i] == OUTPUT_END || console_count == sizeof(console_buffer))
			usb_console_flush();
	}
}

/* The host answers each command on ANSWER_OUT; the test re-enables the FIFO for the next answer. */
static uint8_t usb_read_answer(void) {
	stopwatch_t start = stopwatch_get();
	uint8_t answer = 0;

	USB_FUNC_EP_NUM = EP_OUT(ANSWER_OUT);
	while (!USB_FUNC_RXFSTAT) {
		if (stopwatch_elapsed_ms(start) >= ANSWER_TIMEOUT_MS)
			break;
	}
	if (USB_FUNC_RXFSTAT)
		answer = MMIO8(&USB_FUNC_DATA);
	USB_FUNC_CTRL = USB_FUNC_CTRL_Set_FIFO_En;
	USB_FUNC_EP_NUM = 0;
	usb_clear_protocol_irq(false, ANSWER_OUT);
	return answer;
}

/* SPRU677 sections 13.5.3 and 13.5.5: SET_CONFIGURATION resets the endpoints and sets Dev_Cfg before its status. */
static bool usb_set_configuration(void) {
	for (uint32_t n = 1; n <= ENDPOINTS; n++) {
		USB_FUNC_EP_NUM = (n & 1) ? EP_IN(n) : EP_OUT(n);
		USB_FUNC_CTRL = USB_FUNC_CTRL_Reset_EP;
	}
	USB_FUNC_EP_NUM = EP_OUT(ANSWER_OUT);
	USB_FUNC_CTRL = USB_FUNC_CTRL_Set_FIFO_En;
	USB_FUNC_EP_NUM = 0;
	USB_FUNC_SYSCON2 = USB_FUNC_SYSCON2_Dev_Cfg;
	return usb_ep0_ack_in();
}

bool usb_answer_descriptor(const struct usb_setup *setup) {
	uint8_t type = setup->wValue >> 8;
	const void *data;
	uint16_t size;

	if (type == USB_DT_DEVICE) {
		data = &DEVICE;
		size = sizeof(DEVICE);
	} else if (type == USB_DT_CONFIGURATION) {
		data = &CONFIGURATION;
		size = sizeof(CONFIGURATION);
	} else {
		USB_FUNC_SYSCON2 = USB_FUNC_SYSCON2_Stall_Cmd;
		return true;
	}
	return usb_ep0_send(data, size < setup->wLength ? size : setup->wLength) && usb_ep0_wait_status_out();
}

/*
 * The host tool takes the test output from USB after USB_TEST: the emulator's USB host enumerates the device,
 * host/usbtest.py imports it, configures it and answers on ANSWER_OUT.
 */
bool usb_test_connect(void) {
	printf("# HOST-CMD: USB_TEST\n");
	CONFIG_FUNC_MUX_CTRL_0 |= CONFIG_FUNC_MUX_CTRL_0_VBUS_MODE | CONFIG_FUNC_MUX_CTRL_0_VBUS_CTRL;
	if (!usb_power(true))
		return false;
	usb_configure();
	USB_FUNC_IRQ_SRC = USB_FUNC_IRQ_SRC_DS_Chg | USB_FUNC_IRQ_SRC_SOF;
	USB_FUNC_SYSCON1 = USB_FUNC_SYSCON1_Cfg_Lock | USB_FUNC_SYSCON1_Pullup_En;

	stopwatch_t start = stopwatch_get();
	while (stopwatch_elapsed_ms(start) < ENUMERATION_TIMEOUT_MS) {
		struct usb_setup setup;
		if (!usb_wait_setup(&setup))
			continue;
		if (setup.bRequest == USB_REQ_GET_DESCRIPTOR) {
			if (!usb_answer_descriptor(&setup))
				return false;
		} else if (setup.bRequest == USB_REQ_SET_CONFIGURATION) {
			if (!usb_set_configuration())
				return false;
			console_set_output(usb_console_write);
			return usb_read_answer() == ANSWER_OK;
		} else {
			USB_FUNC_SYSCON2 = USB_FUNC_SYSCON2_Stall_Cmd;
		}
	}
	return false;
}

void usb_test_start_transfer(const char *operation, uint32_t endpoint, uint32_t size) {
	printf("# HOST-CMD: USB_TRANSFER %s %lu %lu\n", operation, endpoint, size);
}

bool usb_test_wait_host(void) {
	return usb_read_answer() == ANSWER_OK;
}

bool usb_test_transfer(const char *operation, uint32_t endpoint, uint32_t size) {
	usb_test_start_transfer(operation, endpoint, size);
	return usb_test_wait_host();
}

void usb_test_fill(uint32_t endpoint, uint8_t *bytes, uint32_t size) {
	for (uint32_t i = 0; i < size; i++)
		bytes[i] = i * 37 + (i >> 8) + 0x53 + endpoint;
}

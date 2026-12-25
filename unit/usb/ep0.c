#include <string.h>

#include "device.h"
#include "test.h"

#define VENDOR_IN				(USB_DIR_IN | USB_TYPE_VENDOR)
#define VENDOR_OUT				USB_TYPE_VENDOR
#define VENDOR_VALUE			0x1234
#define VENDOR_INDEX			0x5678
#define LONG_CONTROL_BYTES		(2 * EP0_BYTES + 2)

static const struct control_case {
	const char *name;
	bool is_in;
	uint16_t size;
} CASES[] = {
	{ "control read of one byte", true, 1 },
	{ "control read of one full packet", true, EP0_BYTES },
	{ "control read of a packet and one byte", true, EP0_BYTES + 1 },
	{ "control read of three packets", true, LONG_CONTROL_BYTES },
	{ "control write without data", false, 0 },
	{ "control write of seven bytes", false, 7 },
	{ "control write of one full packet", false, EP0_BYTES },
	{ "control write of three packets", false, LONG_CONTROL_BYTES },
};

static bool is_vendor_setup(const struct usb_setup *setup, bool is_in, uint16_t size) {
	return setup->bmRequestType == (is_in ? VENDOR_IN : VENDOR_OUT) && setup->bRequest == USB_TEST_REQUEST &&
		setup->wValue == VENDOR_VALUE && setup->wIndex == VENDOR_INDEX && setup->wLength == size;
}

/* SPRU677 sections 13.1 and 13.5.3: each OUT transaction of the data stage fills the EP0 FIFO once it is enabled. */
static bool receive_control(uint8_t *bytes, uint16_t size) {
	uint16_t received = 0;

	while (received < size) {
		USB_FUNC_EP_NUM = EP_OUT(0);
		USB_FUNC_CTRL = USB_FUNC_CTRL_Set_FIFO_En;
		USB_FUNC_EP_NUM = 0;
		if (!usb_wait_irq(USB_FUNC_IRQ_SRC_EP0_RX, USB_TEST_TIMEOUT_MS))
			return false;
		USB_FUNC_IRQ_SRC = USB_FUNC_IRQ_SRC_EP0_RX;
		USB_FUNC_EP_NUM = EP_OUT(0);
		uint16_t count = USB_FUNC_RXFSTAT;
		for (uint16_t i = 0; i < count && received < size; i++)
			bytes[received++] = MMIO8(&USB_FUNC_DATA);
		USB_FUNC_EP_NUM = 0;
		if (!count)
			return false;
	}
	return true;
}

static bool run_case(const struct control_case *c) {
	uint8_t expected[LONG_CONTROL_BYTES];
	uint8_t received[LONG_CONTROL_BYTES];
	struct usb_setup setup;

	usb_test_fill(0, expected, c->size);
	usb_test_start_transfer(c->is_in ? "CONTROL_IN" : "CONTROL_OUT", 0, c->size);
	if (!usb_wait_setup(&setup) || !is_vendor_setup(&setup, c->is_in, c->size))
		return false;
	if (c->is_in) {
		if (!usb_ep0_send(expected, c->size) || !usb_ep0_wait_status_out())
			return false;
	} else {
		if (!receive_control(received, c->size) || memcmp(received, expected, c->size))
			return false;
		if (!usb_ep0_ack_in())
			return false;
	}
	return usb_test_wait_host();
}

/* SPRU677 section 13.5.4: a non-autodecoded request reaches the local host through the setup FIFO. */
static void test_control_transfers(void) {
	test_category("Control transfers");
	for (size_t i = 0; i < sizeof(CASES) / sizeof(CASES[0]); i++)
		test_check(CASES[i].name, run_case(&CASES[i]));
}

/* SPRU677 sections 12.8.2 and 13.5.4: Stall_Cmd stalls the rest of a control transfer and reports STALL. */
static void test_stall_command(void) {
	struct usb_setup setup;

	test_category("Stall command");
	usb_test_start_transfer("STALL_CONTROL_IN", 0, 1);
	test_check("vendor request", usb_wait_setup(&setup) && is_vendor_setup(&setup, true, 1));
	USB_FUNC_SYSCON2 = USB_FUNC_SYSCON2_Stall_Cmd;
	test_check("EP0 IN interrupt", usb_wait_irq(USB_FUNC_IRQ_SRC_EP0_TX, USB_TEST_TIMEOUT_MS));
	USB_FUNC_IRQ_SRC = USB_FUNC_IRQ_SRC_EP0_TX;
	test_check("STALL", usb_read_status(EP_IN(0)) & USB_FUNC_STAT_FLG_STALL);
	test_check("host sees the stall", usb_test_wait_host());
}

int main(void) {
	test_start("USB EP0 test");
#ifdef A_USB_ON
	if (!test_check("host connected", usb_test_connect()))
		return test_finish();
	USB_FUNC_IRQ_EN = USB_FUNC_IRQ_EN_EP0_IE;
	test_control_transfers();
	test_stall_command();
#else
	test_skip("EP0", "the board has no switched USB supply and pullup");
#endif
	return test_finish();
}

#pragma once

#include <omap.h>
#include <stdbool.h>
#include <stdint.h>

/* The endpoints of the test device; host/usbtest.py uses the same layout. */
#define EP0_BYTES				64
#define BULK_BYTES				64
#define DATA_IN					1
#define DATA_OUT				2
#define CONSOLE_IN				3
#define ANSWER_OUT				4
#define USB_TEST_TIMEOUT_MS		1000

#define EP_IN(n)				(USB_FUNC_EP_NUM_EP_Sel | USB_FUNC_EP_NUM_EP_Dir | ((n) << USB_FUNC_EP_NUM_EP_Num_SHIFT))
#define EP_OUT(n)				(USB_FUNC_EP_NUM_EP_Sel | ((n) << USB_FUNC_EP_NUM_EP_Num_SHIFT))

/* USB 1.1 section 9.3: the setup packet. */
struct usb_setup {
	uint8_t bmRequestType;
	uint8_t bRequest;
	uint16_t wValue;
	uint16_t wIndex;
	uint16_t wLength;
} __attribute__((packed));
_Static_assert(sizeof(struct usb_setup) == 8, "USB setup packet size");

/* USB 1.1 Table 9-2: bmRequestType. */
#define USB_DIR_IN				0x80
#define USB_TYPE_VENDOR			0x40
#define USB_RECIP_ENDPOINT		0x02

/* USB 1.1 Table 9-5. */
enum usb_descriptor_type {
	USB_DT_DEVICE = 1,
	USB_DT_CONFIGURATION = 2,
	USB_DT_INTERFACE = 4,
	USB_DT_ENDPOINT = 5,
};

/* USB 1.1 section 9.4 and Table 9-4. */
enum usb_request {
	USB_REQ_GET_STATUS = 0,
	USB_REQ_CLEAR_FEATURE = 1,
	USB_REQ_SET_FEATURE = 3,
	USB_REQ_SET_ADDRESS = 5,
	USB_REQ_GET_DESCRIPTOR = 6,
	USB_REQ_SET_CONFIGURATION = 9,
};

#if defined(BOARD_SOFIA_PINS_SOF_VDD_USB_SOF_VDD_USB) && defined(BOARD_USB_PULLUP_PINS_NOE_A_USB_ON)
/* MMI diagram sheet 3: A_USB_ON is GPIO15; it enables the D+ pullup buffer D3001 while low. */
#define A_USB_ON				(1U << 15)
#endif

/* The vendor request that host/usbtest.py sends for control transfers with test data. */
#define USB_TEST_REQUEST		0x51

bool usb_power(bool is_on);
void usb_configure(void);
bool usb_wait_irq(uint16_t flag, uint32_t timeout_ms);
uint16_t usb_read_status(uint16_t ep);
bool usb_wait_setup(struct usb_setup *setup);
bool usb_wait_endpoint(bool is_in, uint32_t n);
bool usb_drain_endpoint_irqs(bool is_in, uint32_t n);
bool usb_ep0_send(const void *data, uint16_t length);
bool usb_ep0_wait_status_out(void);
bool usb_ep0_ack_in(void);
bool usb_answer_descriptor(const struct usb_setup *setup);
bool usb_test_connect(void);
void usb_test_start_transfer(const char *operation, uint32_t endpoint, uint32_t size);
bool usb_test_wait_host(void);
bool usb_test_transfer(const char *operation, uint32_t endpoint, uint32_t size);
void usb_test_fill(uint32_t endpoint, uint8_t *bytes, uint32_t size);

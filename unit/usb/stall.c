#include "device.h"
#include "test.h"

#define DATA_IN_ADDRESS			(USB_DIR_IN | DATA_IN)
#define FEATURE_ENDPOINT_HALT	0
#define HALTED					1
#define PROBE_BYTES				8

static bool expect_status(uint16_t status) {
	return usb_test_transfer("ENDPOINT_STATUS", DATA_IN_ADDRESS, status) && !(USB_FUNC_IRQ_SRC & USB_FUNC_IRQ_SRC_Setup);
}

/* SPRU677 sections 12.4.2 and 13.2.2: a halted IN endpoint answers STALL and reports it. */
static void test_halt(void) {
	test_category("Halted endpoint");
	USB_FUNC_EP_NUM = EP_IN(DATA_IN);
	USB_FUNC_CTRL = USB_FUNC_CTRL_Set_Halt;
	USB_FUNC_EP_NUM = 0;
	usb_test_start_transfer("STALL_IN", DATA_IN, PROBE_BYTES);
	test_check("EPn_TX on the STALL", usb_wait_endpoint(true, DATA_IN));
	uint16_t status = usb_read_status(EP_IN(DATA_IN));
	test_check("STALL and EP_Halted", (status & USB_FUNC_STAT_FLG_STALL) && (status & USB_FUNC_STAT_FLG_EP_Halted));
	test_check("host sees the stall", usb_test_wait_host());
}

/* SPRU677 section 13.5.2 and Table 94: the core answers GET_STATUS of an endpoint with its halt. */
static void test_get_status(void) {
	test_category("Endpoint GET_STATUS");
	test_check("halted endpoint without a setup interrupt", expect_status(HALTED));
}

/*
 * SPRU677 section 13.5.3 and Table 94: CLEAR_FEATURE(ENDPOINT_HALT) goes to the local host, which resets the
 * endpoint; the next transfer starts with DATA0.
 */
static void test_clear_halt(void) {
	struct usb_setup setup;

	test_category("Clear halt");
	usb_test_start_transfer("CLEAR_HALT", DATA_IN_ADDRESS, 0);
	bool is_setup = usb_wait_setup(&setup);
	test_check("CLEAR_FEATURE reaches the local host", is_setup && setup.bmRequestType == USB_RECIP_ENDPOINT &&
		setup.bRequest == USB_REQ_CLEAR_FEATURE && setup.wValue == FEATURE_ENDPOINT_HALT &&
		setup.wIndex == DATA_IN_ADDRESS);
	USB_FUNC_EP_NUM = EP_IN(DATA_IN);
	USB_FUNC_CTRL = USB_FUNC_CTRL_Reset_EP;
	USB_FUNC_EP_NUM = 0;
	test_check("status stage", usb_ep0_ack_in());
	test_check("host clears the halt", usb_test_wait_host());
	test_check("endpoint no longer halted", expect_status(0));

	uint8_t bytes[PROBE_BYTES];
	usb_test_fill(DATA_IN, bytes, sizeof(bytes));
	usb_test_start_transfer("IN", DATA_IN, sizeof(bytes));
	USB_FUNC_EP_NUM = EP_IN(DATA_IN);
	for (uint32_t i = 0; i < sizeof(bytes); i++)
		MMIO8(&USB_FUNC_DATA) = bytes[i];
	USB_FUNC_CTRL = USB_FUNC_CTRL_Set_FIFO_En;
	USB_FUNC_EP_NUM = 0;
	test_check("transfer after the reset", usb_test_wait_host());
}

int main(void) {
	test_start("USB stall test");
#ifdef A_USB_ON
	if (!test_check("host connected", usb_test_connect()))
		return test_finish();
	test_halt();
	test_get_status();
	test_clear_halt();
#else
	test_skip("Stall", "the board has no switched USB supply and pullup");
#endif
	return test_finish();
}

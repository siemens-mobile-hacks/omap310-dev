#include "device.h"
#include "test.h"

/* USB 1.1 Table 9-8: the configuration descriptor alone, which the host reads before the whole configuration. */
#define CONFIGURATION_HEADER	9
/* USB 1.1 section 7.1.7.1: the host waits 100 ms after it sees the pullup before it resets the device. */
#define ATTACH_DEBOUNCE_MS		100

/*
 * SPRU677 sections 12.8.2, 12.9, 12.10, 13.5 and Table 94: after the pullup the host resets the device, the core
 * decodes SET_ADDRESS itself and passes GET_DESCRIPTOR to the local host through the setup FIFO. The emulator's USB
 * host reads the device descriptor and the configuration; Stall_Cmd stalls the read of the whole configuration.
 */
static void test_enumeration(void) {
	test_category("Enumeration");
	CONFIG_FUNC_MUX_CTRL_0 |= CONFIG_FUNC_MUX_CTRL_0_VBUS_MODE | CONFIG_FUNC_MUX_CTRL_0_VBUS_CTRL;
	usb_configure();
	USB_FUNC_IRQ_EN = USB_FUNC_IRQ_EN_EP0_IE | USB_FUNC_IRQ_EN_DS_Chg_IE;
	test_check("SOF_VDD_USB on", usb_power(true));
	USB_FUNC_IRQ_SRC = USB_FUNC_IRQ_SRC_DS_Chg | USB_FUNC_IRQ_SRC_SOF;
	test_check("no USB reset without Pullup_En", !usb_wait_irq(USB_FUNC_IRQ_SRC_DS_Chg, 2 * ATTACH_DEBOUNCE_MS));
	USB_FUNC_SYSCON1 = USB_FUNC_SYSCON1_Cfg_Lock | USB_FUNC_SYSCON1_Pullup_En;

	test_check("USB reset changes the device state", usb_wait_irq(USB_FUNC_IRQ_SRC_DS_Chg, USB_TEST_TIMEOUT_MS));
	test_eq_u32("reset signaling in the default state",
		USB_FUNC_DEVSTAT_ATT | USB_FUNC_DEVSTAT_DEF | USB_FUNC_DEVSTAT_USB_Reset, USB_FUNC_DEVSTAT);
	USB_FUNC_IRQ_SRC = USB_FUNC_IRQ_SRC_DS_Chg;

	bool is_answered = true;
	bool is_address_seen = false;
	bool is_addressed = false;
	unsigned int descriptors = 0;
	while (usb_wait_irq(USB_FUNC_IRQ_SRC_Setup | USB_FUNC_IRQ_SRC_DS_Chg, USB_TEST_TIMEOUT_MS)) {
		if (USB_FUNC_IRQ_SRC & USB_FUNC_IRQ_SRC_DS_Chg) {
			USB_FUNC_IRQ_SRC = USB_FUNC_IRQ_SRC_DS_Chg;
			is_addressed |= USB_FUNC_DEVSTAT & USB_FUNC_DEVSTAT_ADD;
			continue;
		}

		struct usb_setup setup;
		usb_wait_setup(&setup);
		is_address_seen |= setup.bRequest == USB_REQ_SET_ADDRESS;
		if (setup.bRequest != USB_REQ_GET_DESCRIPTOR || setup.bmRequestType != USB_DIR_IN) {
			is_answered = false;
			break;
		}
		bool is_whole_configuration = (setup.wValue >> 8) == USB_DT_CONFIGURATION &&
			setup.wLength > CONFIGURATION_HEADER;
		if (is_whole_configuration) {
			USB_FUNC_SYSCON2 = USB_FUNC_SYSCON2_Stall_Cmd;
			test_check("Stall_Cmd stalls the data stage", usb_wait_irq(USB_FUNC_IRQ_SRC_EP0_TX, USB_TEST_TIMEOUT_MS));
			USB_FUNC_IRQ_SRC = USB_FUNC_IRQ_SRC_EP0_TX;
			test_check("STALL", usb_read_status(EP_IN(0)) & USB_FUNC_STAT_FLG_STALL);
			break;
		}
		is_answered &= usb_answer_descriptor(&setup);
		descriptors++;
	}
	test_check("descriptors sent through EP0", is_answered && descriptors >= 3);
	test_check("SET_ADDRESS not passed to the local host", !is_address_seen);
	test_check("SET_ADDRESS moves to the addressed state", is_addressed);
	test_check("SOF", USB_FUNC_IRQ_SRC & USB_FUNC_IRQ_SRC_SOF);
	test_eq_u32("frame timer locked on valid SOFs", USB_FUNC_SOF_FT_Lock | USB_FUNC_SOF_TS_OK,
		USB_FUNC_SOF & (USB_FUNC_SOF_FT_Lock | USB_FUNC_SOF_TS_OK));

	/* MMI diagram sheet 3: releasing A_USB_ON lets R3008 disable D3001; SPRU677 section 12.9.3: no SOFs suspend. */
	USB_FUNC_IRQ_SRC = USB_FUNC_IRQ_SRC_DS_Chg;
	GPIO_DIRECTION_CONTROL_REG |= A_USB_ON;
	test_check("A_USB_ON high disconnects", usb_wait_irq(USB_FUNC_IRQ_SRC_DS_Chg, USB_TEST_TIMEOUT_MS));
	test_check("suspended without bus activity", USB_FUNC_DEVSTAT & USB_FUNC_DEVSTAT_SUS);

	USB_FUNC_SYSCON1 = 0;
	USB_FUNC_IRQ_EN = 0;
	usb_power(false);
}

int main(void) {
	test_start("USB enumeration test");
#ifdef A_USB_ON
	test_enumeration();
#else
	test_skip("Enumeration", "the board has no switched USB supply and pullup");
#endif
	return test_finish();
}

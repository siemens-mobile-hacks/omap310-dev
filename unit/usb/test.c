#include "device.h"
#include "test.h"

/* SPRS197D Table 3-27: STAT_FLG resets to 0202h, both FIFO empty flags. */
#define STAT_FLG_RESET			(USB_FUNC_STAT_FLG_Non_ISO_FIFO_Empty | USB_FUNC_STAT_FLG_ISO_FIFO_Empty)

static void usb_set_vbus_ctrl(bool is_inserted) {
	uint32_t mux = CONFIG_FUNC_MUX_CTRL_0 & ~CONFIG_FUNC_MUX_CTRL_0_VBUS_CTRL;

	CONFIG_FUNC_MUX_CTRL_0 = mux | CONFIG_FUNC_MUX_CTRL_0_VBUS_MODE | (is_inserted ? CONFIG_FUNC_MUX_CTRL_0_VBUS_CTRL : 0);
}

static void test_reset_values(void) {
	test_category("Reset values");
	test_eq_u32("SYSCON1", 0, USB_FUNC_SYSCON1);
	test_eq_u32("IRQ_SRC", 0, USB_FUNC_IRQ_SRC);
	test_eq_u32("SOF", 0, USB_FUNC_SOF);
	test_eq_u32("EP0", 0, USB_FUNC_EP0);
	test_eq_u32("STAT_FLG", STAT_FLG_RESET, USB_FUNC_STAT_FLG);
}

/*
 * SPRU677 section 11.5.1: with VBUS_MODE set, VBUS_CTRL tells the attachment. Section 12.9: with DS_Chg_IE set, a
 * change stays in the background DEVSTAT while DS_Chg is pending.
 */
static void test_vbus_detection(void) {
	test_category("Software VBUS detection");
	USB_FUNC_IRQ_EN = 0;
	usb_set_vbus_ctrl(true);
	test_eq_u32("VBUS_CTRL attaches", USB_FUNC_DEVSTAT_ATT, USB_FUNC_DEVSTAT);
	test_check("DS_Chg", USB_FUNC_IRQ_SRC & USB_FUNC_IRQ_SRC_DS_Chg);
	USB_FUNC_IRQ_SRC = USB_FUNC_IRQ_SRC_DS_Chg;

	USB_FUNC_IRQ_EN = USB_FUNC_IRQ_EN_DS_Chg_IE;
	usb_set_vbus_ctrl(false);
	test_eq_u32("first change visible", 0, USB_FUNC_DEVSTAT);
	usb_set_vbus_ctrl(true);
	test_eq_u32("change hidden while DS_Chg is pending", 0, USB_FUNC_DEVSTAT);
	USB_FUNC_IRQ_SRC = USB_FUNC_IRQ_SRC_DS_Chg;
	test_eq_u32("clearing DS_Chg shows the change", USB_FUNC_DEVSTAT_ATT, USB_FUNC_DEVSTAT);
	USB_FUNC_IRQ_SRC = USB_FUNC_IRQ_SRC_DS_Chg;
	USB_FUNC_IRQ_EN = 0;
	usb_set_vbus_ctrl(false);
	USB_FUNC_IRQ_SRC = USB_FUNC_IRQ_SRC_DS_Chg;
}

/* SPRU677 sections 12.4 and 12.5: the local host fills the EP0 FIFO through DATA and controls it through CTRL. */
static void test_fifo_control(void) {
	test_category("Endpoint FIFO control");
	usb_configure();
	USB_FUNC_EP_NUM = EP_IN(0);
	for (int i = 0; i < EP0_BYTES / 2; i++)
		USB_FUNC_DATA = i;
	test_eq_u32("full after the FIFO size", USB_FUNC_STAT_FLG_Non_ISO_FIFO_Full,
		USB_FUNC_STAT_FLG & (USB_FUNC_STAT_FLG_Non_ISO_FIFO_Full | USB_FUNC_STAT_FLG_Non_ISO_FIFO_Empty));
	USB_FUNC_CTRL = USB_FUNC_CTRL_Set_FIFO_En;
	test_check("Set_FIFO_En", USB_FUNC_STAT_FLG & USB_FUNC_STAT_FLG_FIFO_En);
	USB_FUNC_CTRL = USB_FUNC_CTRL_Clr_EP;
	test_eq_u32("Clr_EP empties the FIFO and clears FIFO_En", STAT_FLG_RESET, USB_FUNC_STAT_FLG);
	USB_FUNC_CTRL = USB_FUNC_CTRL_Set_Halt;
	test_check("Set_Halt", USB_FUNC_STAT_FLG & USB_FUNC_STAT_FLG_EP_Halted);
	USB_FUNC_CTRL = USB_FUNC_CTRL_Clr_Halt;
	test_eq_u32("Clr_Halt", 0, USB_FUNC_STAT_FLG & USB_FUNC_STAT_FLG_EP_Halted);
	USB_FUNC_EP_NUM = 0;
	USB_FUNC_SYSCON1 = 0;
}

/*
 * SPRU677 section 11.5.2: CONF_MOD_USB_W2FC_VBUS_MODE_R selects the DVDD2 detection cell; on the SX1 SOF_VDD_USB
 * supplies DVDD2 (MMI diagram sheet 3, SPRS197D Table 2-3).
 */
static void test_supply_detection(void) {
	test_category("VBUS detection from DVDD2");
	CONFIG_FUNC_MUX_CTRL_0 &= ~(CONFIG_FUNC_MUX_CTRL_0_VBUS_MODE | CONFIG_FUNC_MUX_CTRL_0_VBUS_CTRL);
	CONFIG_MOD_CONF_CTRL_0 |= CONFIG_MOD_CONF_CTRL_0_CONF_MOD_USB_W2FC_VBUS_MODE_R;
	test_eq_u32("detached without DVDD2", 0, USB_FUNC_DEVSTAT & USB_FUNC_DEVSTAT_ATT);
	test_check("SOF_VDD_USB on", usb_power(true));
	test_eq_u32("attached with DVDD2", USB_FUNC_DEVSTAT_ATT, USB_FUNC_DEVSTAT & USB_FUNC_DEVSTAT_ATT);
	test_check("SOF_VDD_USB off", usb_power(false));
	test_eq_u32("detached again", 0, USB_FUNC_DEVSTAT & USB_FUNC_DEVSTAT_ATT);
	CONFIG_MOD_CONF_CTRL_0 &= ~CONFIG_MOD_CONF_CTRL_0_CONF_MOD_USB_W2FC_VBUS_MODE_R;
}

int main(void) {
	test_start("USB function test");
	test_reset_values();
	test_vbus_detection();
	test_fifo_control();
#ifdef A_USB_ON
	test_supply_detection();
#else
	test_skip("VBUS detection from DVDD2", "the board does not switch DVDD2");
#endif
	return test_finish();
}

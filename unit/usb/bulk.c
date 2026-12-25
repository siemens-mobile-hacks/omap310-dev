#include <string.h>

#include "device.h"
#include "test.h"

#define SHORT_BYTES				7
#define LONG_IN_BYTES			(2 * BULK_BYTES + 2)

static void enable_fifo(uint16_t ep) {
	USB_FUNC_EP_NUM = ep;
	USB_FUNC_CTRL = USB_FUNC_CTRL_Set_FIFO_En;
	USB_FUNC_EP_NUM = ep & ~USB_FUNC_EP_NUM_EP_Sel;
}

/* Reads the RX FIFO of DATA_OUT and deselects it; returns the byte count that RXFSTAT gave. */
static uint16_t read_data_out(uint8_t *bytes, uint16_t *status) {
	USB_FUNC_EP_NUM = EP_OUT(DATA_OUT);
	*status = USB_FUNC_STAT_FLG;
	uint16_t count = USB_FUNC_RXFSTAT;
	for (uint16_t i = 0; i < count; i++)
		bytes[i] = MMIO8(&USB_FUNC_DATA);
	USB_FUNC_EP_NUM = 0;
	return count;
}

/* SPRU677 section 13.1.1: an enabled RX FIFO takes one packet, acknowledges it and disables itself. */
static void test_bulk_out(uint16_t size) {
	uint8_t expected[BULK_BYTES];
	uint8_t received[BULK_BYTES];
	uint16_t status;

	usb_test_fill(DATA_OUT, expected, size);
	enable_fifo(EP_OUT(DATA_OUT));
	test_check("host sends the packet", usb_test_transfer("OUT", DATA_OUT, size));
	test_check("EPn_RX names the endpoint", usb_wait_endpoint(false, DATA_OUT));
	uint16_t count = read_data_out(received, &status);
	test_eq_u32("RXF_Count", size, count);
	test_eq_u32("ACK, FIFO_En cleared", USB_FUNC_STAT_FLG_ACK,
		status & (USB_FUNC_STAT_FLG_ACK | USB_FUNC_STAT_FLG_NAK | USB_FUNC_STAT_FLG_FIFO_En));
	test_check("data", !memcmp(received, expected, size));
}

/* SPRU677 sections 12.5.8 and 12.7.2: with Nak_En a disabled RX FIFO reports the NAK and interrupts. */
static void test_nak_report(void) {
	uint8_t received[BULK_BYTES];
	uint16_t status;

	test_category("NAK report");
	USB_FUNC_SYSCON1 |= USB_FUNC_SYSCON1_Nak_En;
	usb_test_start_transfer("OUT", DATA_OUT, SHORT_BYTES);
	test_check("EPn_RX on the NAK", usb_wait_endpoint(false, DATA_OUT));
	test_check("NAK", usb_read_status(EP_OUT(DATA_OUT)) & USB_FUNC_STAT_FLG_NAK);
	enable_fifo(EP_OUT(DATA_OUT));
	test_check("host sends the packet", usb_test_wait_host());
	read_data_out(received, &status);
	USB_FUNC_SYSCON1 &= ~USB_FUNC_SYSCON1_Nak_En;
}

/* SPRU677 section 13.2: FIFO_En sends the TX FIFO at the next IN token, one packet each. */
static void test_bulk_in(uint16_t size) {
	uint8_t bytes[LONG_IN_BYTES];
	bool is_acked = true;

	usb_test_fill(DATA_IN, bytes, size);
	usb_test_start_transfer("IN", DATA_IN, size);
	for (uint16_t offset = 0; offset < size; offset += BULK_BYTES) {
		uint16_t count = size - offset < BULK_BYTES ? size - offset : BULK_BYTES;
		USB_FUNC_EP_NUM = EP_IN(DATA_IN);
		for (uint16_t i = 0; i < count; i++)
			MMIO8(&USB_FUNC_DATA) = bytes[offset + i];
		USB_FUNC_CTRL = USB_FUNC_CTRL_Set_FIFO_En;
		USB_FUNC_EP_NUM = 0;
		is_acked &= usb_wait_endpoint(true, DATA_IN) && (usb_read_status(EP_IN(DATA_IN)) & USB_FUNC_STAT_FLG_ACK);
	}
	test_check("every packet acknowledged", is_acked);
	test_check("host receives the data", usb_test_wait_host());
}

int main(void) {
	test_start("USB bulk test");
#ifdef A_USB_ON
	if (!test_check("host connected", usb_test_connect()))
		return test_finish();
	test_category("Bulk OUT of a full packet");
	test_bulk_out(BULK_BYTES);
	test_category("Bulk OUT of a short packet");
	test_bulk_out(SHORT_BYTES);
	test_nak_report();
	test_category("Bulk IN of a full packet");
	test_bulk_in(BULK_BYTES);
	test_category("Bulk IN of three packets");
	test_bulk_in(LONG_IN_BYTES);
#else
	test_skip("Bulk", "the board has no switched USB supply and pullup");
#endif
	return test_finish();
}

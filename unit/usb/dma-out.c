#include <string.h>

#include "device.h"
#include "test.h"

#define DMA_CH					0
#define USB_DMA_CH				0
#define SHORT_END_BYTES			(2 * BULK_BYTES + 2)
#define ODD_END_BYTES			(BULK_BYTES + 3)
#define STOP_PACKETS			2
#define MAX_BYTES				SHORT_END_BYTES

static uint8_t buffer[MAX_BYTES] __attribute__((aligned(2)));

/* SPRU677 section 17.7: a receive request moves one element; the transfer size is unknown to the system DMA. */
static void dma_start(uint32_t data_type, uint16_t elements) {
	uint32_t from = (uint32_t) &USB_FUNC_DATA_DMA;
	uint32_t to = (uint32_t) buffer;

	memset(buffer, 0, sizeof(buffer));
	DMA_CSDP(DMA_CH) = data_type | DMA_CSDP_SRC_TIPB | DMA_CSDP_DST_EMIFF;
	DMA_CSSA_L(DMA_CH) = from;
	DMA_CSSA_U(DMA_CH) = from >> 16;
	DMA_CDSA_L(DMA_CH) = to;
	DMA_CDSA_U(DMA_CH) = to >> 16;
	DMA_CEN(DMA_CH) = elements;
	DMA_CFN(DMA_CH) = 1;
	DMA_CCR(DMA_CH) = DMA_CCR_SRC_AMODE_CONSTANT | DMA_CCR_DST_AMODE_POST_INC | DMA_CCR_SYNC_USB_FUNC_RX0 | DMA_CCR_EN;
}

static void enable_fifo(void) {
	USB_FUNC_EP_NUM = EP_OUT(DATA_OUT);
	USB_FUNC_CTRL = USB_FUNC_CTRL_Set_FIFO_En;
	USB_FUNC_EP_NUM = 0;
}

/*
 * SPRU677 sections 12.12.3, 12.14 and 17.2: the end of the transfer interrupts once the FIFO is read; it names the
 * endpoint, keeps the FIFO disabled and sends no EPn_RX.
 */
static void check_received(uint16_t size, uint16_t flags, bool is_odd) {
	uint8_t expected[MAX_BYTES];

	usb_test_fill(DATA_OUT, expected, size);
	test_check("host sends the data", usb_test_transfer("OUT", DATA_OUT, size));
	usb_wait_irq(USB_FUNC_IRQ_SRC_RXn_EOT, USB_TEST_TIMEOUT_MS);
	test_eq_u32("RXn_EOT with the expected RXn_Cnt", flags,
		USB_FUNC_IRQ_SRC & (USB_FUNC_IRQ_SRC_RXn_EOT | USB_FUNC_IRQ_SRC_RXn_Cnt));
	uint16_t status = USB_FUNC_DMAN_STAT;
	test_eq_u32("DMAN_STAT names the endpoint", DATA_OUT,
		(status & USB_FUNC_DMAN_STAT_DMAn_RX_IT_src) >> USB_FUNC_DMAN_STAT_DMAn_RX_IT_src_SHIFT);
	test_eq_u32("DMAn_RX_SB tells an odd last packet", is_odd ? USB_FUNC_DMAN_STAT_DMAn_RX_SB : 0,
		status & USB_FUNC_DMAN_STAT_DMAn_RX_SB);
	test_check("data in memory", !memcmp(buffer, expected, size));
	test_eq_u32("FIFO stays disabled", 0, usb_read_status(EP_OUT(DATA_OUT)) & USB_FUNC_STAT_FLG_FIFO_En);
	test_check("no EPn_RX for a DMA endpoint", !usb_drain_endpoint_irqs(false, DATA_OUT));
	USB_FUNC_IRQ_SRC = USB_FUNC_IRQ_SRC_RXn_EOT | USB_FUNC_IRQ_SRC_RXn_Cnt;
	test_eq_u32("clearing RXn_EOT clears DMAN_STAT", 0, USB_FUNC_DMAN_STAT & USB_FUNC_DMAN_STAT_DMAn_RX_IT_src);
	DMA_CCR(DMA_CH) = 0;
}

/* SPRU677 section 12.12.3: a packet shorter than the buffer ends the transfer. */
static void test_short_end(void) {
	test_category("End on a short packet");
	dma_start(DMA_CSDP_DATA_TYPE_S16, SHORT_END_BYTES / 2);
	USB_FUNC_RXDMA(USB_DMA_CH) = USB_FUNC_RXDMA_RXn_TC;
	enable_fifo();
	check_received(SHORT_END_BYTES, USB_FUNC_IRQ_SRC_RXn_EOT, false);
}

/* SPRU677 section 12.14.1: DMAn_RX_SB tells the odd byte of the last packet. */
static void test_odd_end(void) {
	test_category("End on an odd packet");
	dma_start(DMA_CSDP_DATA_TYPE_S8, ODD_END_BYTES);
	USB_FUNC_RXDMA(USB_DMA_CH) = USB_FUNC_RXDMA_RXn_TC;
	enable_fifo();
	check_received(ODD_END_BYTES, USB_FUNC_IRQ_SRC_RXn_EOT, true);
}

/* SPRU677 sections 12.19.1 and 12.12.2: RXn_Stop ends the transfer after RXn_TC + 1 packets with RXn_Cnt. */
static void test_stop(void) {
	test_category("End after a transaction count");
	dma_start(DMA_CSDP_DATA_TYPE_S16, STOP_PACKETS * BULK_BYTES / 2);
	USB_FUNC_RXDMA(USB_DMA_CH) = USB_FUNC_RXDMA_RXn_Stop | (STOP_PACKETS - 1);
	enable_fifo();
	check_received(STOP_PACKETS * BULK_BYTES, USB_FUNC_IRQ_SRC_RXn_EOT | USB_FUNC_IRQ_SRC_RXn_Cnt, false);
}

int main(void) {
	test_start("USB DMA OUT test");
#ifdef A_USB_ON
	if (!test_check("host connected", usb_test_connect()))
		return test_finish();
	USB_FUNC_RXDMA_CFG = DATA_OUT << USB_FUNC_RXDMA_CFG_RXDMA0_EP_SHIFT;
	USB_FUNC_DMA_IRQ_EN = USB_FUNC_DMA_IRQ_EN_RX0_EOT_IE | USB_FUNC_DMA_IRQ_EN_RX0_Cnt_IE;
	test_short_end();
	test_odd_end();
	test_stop();
	USB_FUNC_RXDMA_CFG = 0;
#else
	test_skip("DMA OUT", "the board has no switched USB supply and pullup");
#endif
	return test_finish();
}

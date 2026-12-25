#include "device.h"
#include "test.h"

#define DMA_CH					0
#define USB_DMA_CH				0
#define PACKETS					3
#define SHORT_BYTES				7
#define MAX_BYTES				(PACKETS * BULK_BYTES)

static uint8_t buffer[MAX_BYTES] __attribute__((aligned(2)));

/* SPRU677 section 17.7: a transmit request moves one frame, which the software sizes to the transfer. */
static void dma_start(uint32_t data_type, uint16_t elements, uint16_t frames) {
	uint32_t from = (uint32_t) buffer;
	uint32_t to = (uint32_t) &USB_FUNC_DATA_DMA;

	DMA_CSDP(DMA_CH) = data_type | DMA_CSDP_SRC_EMIFF | DMA_CSDP_DST_TIPB;
	DMA_CSSA_L(DMA_CH) = from;
	DMA_CSSA_U(DMA_CH) = from >> 16;
	DMA_CDSA_L(DMA_CH) = to;
	DMA_CDSA_U(DMA_CH) = to >> 16;
	DMA_CEN(DMA_CH) = elements;
	DMA_CFN(DMA_CH) = frames;
	DMA_CICR(DMA_CH) = DMA_CICR_BLOCK_IE;
	DMA_CCR(DMA_CH) = DMA_CCR_SRC_AMODE_POST_INC | DMA_CCR_DST_AMODE_CONSTANT | DMA_CCR_FS |
		DMA_CCR_SYNC_USB_FUNC_TX0 | DMA_CCR_EN;
}

/* SPRU677 sections 12.12.1 and 12.14.3: TXn_Done names the endpoint in DMAN_STAT and no EPn_TX comes. */
static void check_done(const char *operation, uint16_t size) {
	test_check("host receives the data", usb_test_transfer(operation, DATA_IN, size));
	test_check("TXn_Done", usb_wait_irq(USB_FUNC_IRQ_SRC_TXn_Done, USB_TEST_TIMEOUT_MS));
	test_eq_u32("DMAN_STAT names the endpoint", DATA_IN,
		(USB_FUNC_DMAN_STAT & USB_FUNC_DMAN_STAT_DMAn_TX_IT_src) >> USB_FUNC_DMAN_STAT_DMAn_TX_IT_src_SHIFT);
	test_check("system DMA block done", DMA_CSR(DMA_CH) & DMA_CSR_BLOCK);
	test_check("no EPn_TX for a DMA endpoint", !usb_drain_endpoint_irqs(true, DATA_IN));
	USB_FUNC_IRQ_SRC = USB_FUNC_IRQ_SRC_TXn_Done;
	DMA_CCR(DMA_CH) = 0;
}

/* SPRU677 section 12.18.1: with TXn_EOT clear TXn_TSC counts whole buffers. */
static void test_buffers(void) {
	test_category("Buffer count");
	usb_test_fill(DATA_IN, buffer, MAX_BYTES);
	dma_start(DMA_CSDP_DATA_TYPE_S16, BULK_BYTES / 2, PACKETS);
	USB_FUNC_TXDMA(USB_DMA_CH) = USB_FUNC_TXDMA_TXn_Start | PACKETS;
	check_done("IN", MAX_BYTES);
}

/* SPRU677 section 12.18.1: with TXn_EOT set TXn_TSC counts bytes; a short last packet ends the transfer. */
static void test_short_bytes(void) {
	test_category("Byte count with a short packet");
	usb_test_fill(DATA_IN, buffer, SHORT_BYTES);
	dma_start(DMA_CSDP_DATA_TYPE_S8, SHORT_BYTES, 1);
	USB_FUNC_TXDMA(USB_DMA_CH) = USB_FUNC_TXDMA_TXn_EOT | USB_FUNC_TXDMA_TXn_Start | SHORT_BYTES;
	check_done("IN", SHORT_BYTES);
}

/* SPRU677 section 12.18.1: a byte count of whole buffers ends with a zero-length packet before TXn_Done. */
static void test_whole_bytes(void) {
	test_category("Byte count of a whole buffer");
	usb_test_fill(DATA_IN, buffer, BULK_BYTES);
	dma_start(DMA_CSDP_DATA_TYPE_S8, BULK_BYTES, 1);
	USB_FUNC_TXDMA(USB_DMA_CH) = USB_FUNC_TXDMA_TXn_EOT | USB_FUNC_TXDMA_TXn_Start | BULK_BYTES;
	check_done("IN_ZLP", BULK_BYTES);
}

int main(void) {
	test_start("USB DMA IN test");
#ifdef A_USB_ON
	if (!test_check("host connected", usb_test_connect()))
		return test_finish();
	USB_FUNC_TXDMA_CFG = DATA_IN << USB_FUNC_TXDMA_CFG_TXDMA0_EP_SHIFT;
	USB_FUNC_DMA_IRQ_EN = USB_FUNC_DMA_IRQ_EN_TX0_Done_IE;
	test_buffers();
	test_short_bytes();
	test_whole_bytes();
	USB_FUNC_TXDMA_CFG = 0;
#else
	test_skip("DMA IN", "the board has no switched USB supply and pullup");
#endif
	return test_finish();
}

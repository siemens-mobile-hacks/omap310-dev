#include <omap.h>
#include <stopwatch.h>

#include "test.h"

#define CH						0
#define SHARED_CH				6
#define CH_LINE					(1U << DMA_CH0_CH6_IRQ)
#define WORDS					16
#define TIMEOUT_MS				10
/* SPRU674 Tables 10 and 14 */
#define GCR_RESET				DMA_GCR_AUTOGATING_ON
#define CICR_RESET				(DMA_CICR_TOUT_IE | DMA_CICR_DROP_IE)
#define FILL_PATTERN			0xA5C3E1F0

static uint32_t src[WORDS] __attribute__((aligned(16)));
static uint32_t dst[WORDS * 2] __attribute__((aligned(16)));

static void dma_set_block(int ch, const void *from, void *to, uint32_t elements, uint32_t frames) {
	uint32_t from_addr = (uint32_t) from;
	uint32_t to_addr = (uint32_t) to;

	DMA_CSDP(ch) = DMA_CSDP_DATA_TYPE_S32 | DMA_CSDP_SRC_EMIFF | DMA_CSDP_DST_EMIFF;
	DMA_CSSA_L(ch) = from_addr;
	DMA_CSSA_U(ch) = from_addr >> 16;
	DMA_CDSA_L(ch) = to_addr;
	DMA_CDSA_U(ch) = to_addr >> 16;
	DMA_CEN(ch) = elements;
	DMA_CFN(ch) = frames;
}

/* SPRU674 Table 13: the DMA clears EN once the transfer is accomplished. */
static bool dma_wait_for_end(int ch) {
	stopwatch_t start = stopwatch_get();

	while (DMA_CCR(ch) & DMA_CCR_EN) {
		if (stopwatch_elapsed_ms(start) >= TIMEOUT_MS)
			return false;
	}
	return true;
}

static bool dma_is_copied(const uint32_t *to, const uint32_t *from, int words) {
	for (int i = 0; i < words; i++) {
		if (to[i] != from[i])
			return false;
	}
	return true;
}

static void test_reset_values(void) {
	test_category("Reset values");
	test_eq_u32("GCR", GCR_RESET, DMA_GCR);
	test_eq_u32("CCR", 0, DMA_CCR(CH));
	test_eq_u32("CICR", CICR_RESET, DMA_CICR(CH));
	test_eq_u32("CSR", 0, DMA_CSR(CH));
}

/* SPRU674 section 3.1.3: an unsynchronized channel moves its whole block once EN is set. */
static void test_block_copy(void) {
	test_category("Unsynchronized block");
	for (int i = 0; i < WORDS; i++)
		src[i] = 0x11111111U * i + 0x01020304;
	dma_set_block(CH, src, dst, WORDS, 1);
	DMA_CICR(CH) = DMA_CICR_BLOCK_IE;
	IH_ITR(IH1) = ~CH_LINE;

	DMA_CCR(CH) = DMA_CCR_SRC_AMODE_POST_INC | DMA_CCR_DST_AMODE_POST_INC | DMA_CCR_EN;
	test_check("EN cleared at the end", dma_wait_for_end(CH));
	test_check("data copied", dma_is_copied(dst, src, WORDS));
	test_check("request in IH1", test_wait_for_flag(&IH_ITR(IH1), CH_LINE, TIMEOUT_MS));
	test_eq_u32("CSR.BLOCK", DMA_CSR_BLOCK, DMA_CSR(CH));
	test_eq_u32("reading clears CSR", 0, DMA_CSR(CH));
	IH_ITR(IH1) = ~CH_LINE;
	test_eq_u32("interrupt released", 0, IH_ITR(IH1) & CH_LINE);
}

/* SPRU674 section 3.1.15: half frame, end of frame, start of last frame and end of block events. */
static void test_frame_events(void) {
	test_category("Frame events");
	dma_set_block(CH, src, dst, WORDS / 2, 2);
	DMA_CICR(CH) = DMA_CICR_HALF_IE | DMA_CICR_FRAME_IE | DMA_CICR_LAST_IE | DMA_CICR_BLOCK_IE;

	DMA_CCR(CH) = DMA_CCR_SRC_AMODE_POST_INC | DMA_CCR_DST_AMODE_POST_INC | DMA_CCR_EN;
	test_check("EN cleared at the end", dma_wait_for_end(CH));
	test_eq_u32("CSR", DMA_CSR_HALF | DMA_CSR_FRAME | DMA_CSR_LAST | DMA_CSR_BLOCK, DMA_CSR(CH));

	DMA_CICR(CH) = DMA_CICR_FRAME_IE;
	DMA_CCR(CH) = DMA_CCR_SRC_AMODE_POST_INC | DMA_CCR_DST_AMODE_POST_INC | DMA_CCR_EN;
	dma_wait_for_end(CH);
	test_eq_u32("disabled events stay clear", DMA_CSR_FRAME, DMA_CSR(CH));
}

/*
 * SPRU674 sections 3.1.8 and 3.1.11: a constant source repeats one word; with EI = 1 and FI = 9 the double index
 * destination writes two consecutive words per frame and leaves a gap of two words after each frame.
 */
static void test_addressing_modes(void) {
	test_category("Addressing modes");
	src[0] = FILL_PATTERN;
	for (int i = 0; i < WORDS * 2; i++)
		dst[i] = 0;
	dma_set_block(CH, src, dst, 2, 4);
	DMA_CEI(CH) = 1;
	DMA_CFI(CH) = 2 * sizeof(uint32_t) + 1;
	DMA_CICR(CH) = 0;

	DMA_CCR(CH) = DMA_CCR_SRC_AMODE_CONSTANT | DMA_CCR_DST_AMODE_DOUBLE_INDEX | DMA_CCR_EN;
	test_check("EN cleared at the end", dma_wait_for_end(CH));
	bool is_layout_right = true;
	for (int i = 0; i < 16; i++) {
		uint32_t expected = (i % 4) < 2 ? FILL_PATTERN : 0;
		if (dst[i] != expected)
			is_layout_right = false;
	}
	test_check("two words per frame, a gap of two words", is_layout_right);
}

/* SPRU674 Table 15: channels 0 and 6 share a status read that clears both. */
static void test_shared_status(void) {
	test_category("Shared status");
	dma_set_block(SHARED_CH, src, dst, WORDS, 1);
	DMA_CICR(SHARED_CH) = DMA_CICR_BLOCK_IE;
	DMA_CCR(SHARED_CH) = DMA_CCR_SRC_AMODE_POST_INC | DMA_CCR_DST_AMODE_POST_INC | DMA_CCR_EN;
	dma_wait_for_end(SHARED_CH);

	test_eq_u32("channel 6 in ALT_STATUS of channel 0", DMA_CSR_BLOCK << DMA_CSR_ALT_STATUS_SHIFT, DMA_CSR(CH));
	test_eq_u32("the read cleared channel 6", 0, DMA_CSR(SHARED_CH));
}

int main(void) {
	test_start("DMA test");
	test_reset_values();
	test_block_copy();
	test_frame_events();
	test_addressing_modes();
	test_shared_status();
	return test_finish();
}

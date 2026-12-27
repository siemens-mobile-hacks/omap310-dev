#include <omap.h>
#include <stopwatch.h>

#include "test.h"

#define CAMERA_LINE				(1U << (CAMERA_IRQ - IRQ_L1(0)))
/* SPRU684 Table 6: THRESHOLD resets to 1. */
#define MODE_RESET				(1 << CAMERA_MODE_THRESHOLD_SHIFT)
#define IT_STATUS_FLAGS			(CAMERA_IT_STATUS_V_UP | CAMERA_IT_STATUS_V_DOWN | CAMERA_IT_STATUS_H_UP | \
	CAMERA_IT_STATUS_H_DOWN | CAMERA_IT_STATUS_FIFO_FULL | CAMERA_IT_STATUS_DATA_TRANSFER)
#define MODE_FIELDS				(CAMERA_MODE_ORDERCAMD | CAMERA_MODE_EN_V_UP | CAMERA_MODE_EN_V_DOWN | \
	CAMERA_MODE_EN_H_UP | CAMERA_MODE_EN_H_DOWN | CAMERA_MODE_DMA | CAMERA_MODE_THRESHOLD | CAMERA_MODE_EN_NIRQ | \
	CAMERA_MODE_EN_FIFO_FULL | CAMERA_MODE_RAZ_FIFO)
#define PEAK_COUNT				5
#define DMA_CH					0
#define DMA_WORDS				4
#define TIMEOUT_MS				10

static uint32_t dma_words[DMA_WORDS];

static bool camera_is_dpll_requested(void) {
	return ULPD_STATUS_REQ_REG & ULPD_STATUS_REQ_REG_CAM_DPLL_MCLK_REQ;
}

/* SPRU684 section 1.1.10: MCLK_EN must be set before any other register access. */
static void test_reset_values(void) {
	test_category("Reset values");
	CAMERA_CTRLCLOCK = CAMERA_CTRLCLOCK_MCLK_EN;
	test_eq_u32("IT_STATUS", 0, CAMERA_IT_STATUS & IT_STATUS_FLAGS);
	test_eq_u32("MODE", MODE_RESET, CAMERA_MODE & MODE_FIELDS);
	test_eq_u32("GPIO", 0, CAMERA_GPIO & CAMERA_GPIO_CAM_RST);
	test_eq_u32("PEAK_COUNTER", 0, CAMERA_PEAK_COUNTER & CAMERA_PEAK_COUNTER_PEAK_COUNTER);
	CAMERA_CTRLCLOCK = 0;
}

/*
 * SPRU684 section 1.1.6, SPRU678A Table 38: DPLL_EN or FOSCMOD bit 2 requests the 48-MHz DPLL. SPRZ016F CMR_1: the
 * request goes away only while the 12-MHz clock runs, so clearing both in one write leaves it set.
 */
static void test_dpll_request(void) {
	test_category("48-MHz clock request");
	test_check("no request after reset", !camera_is_dpll_requested());

	CAMERA_CTRLCLOCK = CAMERA_CTRLCLOCK_MCLK_EN;
	test_check("no request for the 12-MHz clock", !camera_is_dpll_requested());
	CAMERA_CTRLCLOCK = CAMERA_CTRLCLOCK_MCLK_EN | CAMERA_CTRLCLOCK_DPLL_EN;
	test_check("request by DPLL_EN", camera_is_dpll_requested());
	CAMERA_CTRLCLOCK = CAMERA_CTRLCLOCK_MCLK_EN;
	test_check("released with MCLK_EN", !camera_is_dpll_requested());

	CAMERA_CTRLCLOCK = CAMERA_CTRLCLOCK_MCLK_EN | CAMERA_CTRLCLOCK_FOSCMOD_CLK_24MHZ;
	test_check("request by FOSCMOD bit 2", camera_is_dpll_requested());
	CAMERA_CTRLCLOCK = CAMERA_CTRLCLOCK_MCLK_EN;
	test_check("released by FOSCMOD bit 2", !camera_is_dpll_requested());

	CAMERA_CTRLCLOCK = CAMERA_CTRLCLOCK_MCLK_EN | CAMERA_CTRLCLOCK_DPLL_EN;
	CAMERA_CTRLCLOCK = 0;
	test_check("kept when MCLK_EN goes in the same write", camera_is_dpll_requested());
	CAMERA_CTRLCLOCK = CAMERA_CTRLCLOCK_MCLK_EN;
	test_check("released once the 12-MHz clock runs", !camera_is_dpll_requested());
	CAMERA_CTRLCLOCK = 0;
	test_check("stays released without MCLK_EN", !camera_is_dpll_requested());
}

/*
 * SPRU684 section 1.1.5: with THRESHOLD = 0 the trigger is always reached, data or not. EN_NIRQ passes it to the MPU
 * as DATA_TRANSFER; reading IT_STATUS clears the status and the interrupt (section 1.1.7).
 */
static void test_data_interrupt(void) {
	test_category("Data transfer interrupt at threshold 0");
	CAMERA_CTRLCLOCK = CAMERA_CTRLCLOCK_MCLK_EN;
	IH_ITR(IH1) = ~CAMERA_LINE;

	CAMERA_MODE = 0;
	test_check("no interrupt without EN_NIRQ", !test_wait_for_flag(&IH_ITR(IH1), CAMERA_LINE, TIMEOUT_MS));
	CAMERA_MODE = CAMERA_MODE_EN_NIRQ;
	test_check("interrupt with EN_NIRQ", test_wait_for_flag(&IH_ITR(IH1), CAMERA_LINE, TIMEOUT_MS));
	test_eq_u32("DATA_TRANSFER", CAMERA_IT_STATUS_DATA_TRANSFER, CAMERA_IT_STATUS & CAMERA_IT_STATUS_DATA_TRANSFER);

	CAMERA_MODE = MODE_RESET;
	(void) CAMERA_IT_STATUS;
	IH_ITR(IH1) = ~CAMERA_LINE;
	test_eq_u32("interrupt released", 0, IH_ITR(IH1) & CAMERA_LINE);
	test_eq_u32("status cleared by the read", 0, CAMERA_IT_STATUS & CAMERA_IT_STATUS_DATA_TRANSFER);
	CAMERA_CTRLCLOCK = 0;
}

/* SPRU684 section 1.1.3 and Table 10: RAZ_FIFO clears the peak counter, which software may also write. */
static void test_raz_fifo(void) {
	test_category("FIFO reset");
	CAMERA_CTRLCLOCK = CAMERA_CTRLCLOCK_MCLK_EN;
	CAMERA_PEAK_COUNTER = PEAK_COUNT;
	test_eq_u32("PEAK_COUNTER written", PEAK_COUNT, CAMERA_PEAK_COUNTER & CAMERA_PEAK_COUNTER_PEAK_COUNTER);
	CAMERA_MODE = MODE_RESET | CAMERA_MODE_RAZ_FIFO;
	test_eq_u32("PEAK_COUNTER cleared by RAZ_FIFO", 0, CAMERA_PEAK_COUNTER & CAMERA_PEAK_COUNTER_PEAK_COUNTER);
	CAMERA_MODE = MODE_RESET;
	CAMERA_CTRLCLOCK = 0;
}

/* SPRU674 section 3.1.3: element synchronization moves one CAMDATA word per request. */
static void camera_start_dma(void) {
	uint32_t from = (uint32_t) &CAMERA_CAMDATA;
	uint32_t to = (uint32_t) dma_words;

	DMA_CSDP(DMA_CH) = DMA_CSDP_DATA_TYPE_S32 | DMA_CSDP_SRC_TIPB | DMA_CSDP_DST_EMIFF;
	DMA_CSSA_L(DMA_CH) = from;
	DMA_CSSA_U(DMA_CH) = from >> 16;
	DMA_CDSA_L(DMA_CH) = to;
	DMA_CDSA_U(DMA_CH) = to >> 16;
	DMA_CEN(DMA_CH) = DMA_WORDS;
	DMA_CFN(DMA_CH) = 1;
	DMA_CCR(DMA_CH) = DMA_CCR_SRC_AMODE_CONSTANT | DMA_CCR_DST_AMODE_POST_INC | DMA_CCR_FS_ELEMENT |
		DMA_CCR_SYNC_CAMERA_RX | DMA_CCR_EN;
}

static bool camera_wait_for_dma_end(void) {
	stopwatch_t start = stopwatch_get();

	while (DMA_CCR(DMA_CH) & DMA_CCR_EN) {
		if (stopwatch_elapsed_ms(start) >= TIMEOUT_MS)
			return false;
	}
	return true;
}

/* SPRU684 sections 1.1.5 and 1.1.8, SPRU674 Table 9: in the DMA mode the reached trigger requests DMA_REQ[20]. */
static void test_dma_request(void) {
	test_category("DMA request at threshold 0");
	CAMERA_CTRLCLOCK = CAMERA_CTRLCLOCK_MCLK_EN;
	CAMERA_MODE = 0;
	camera_start_dma();
	test_check("no request without the DMA mode", !camera_wait_for_dma_end());

	CAMERA_MODE = CAMERA_MODE_DMA;
	test_check("block moved in the DMA mode", camera_wait_for_dma_end());

	DMA_CCR(DMA_CH) = 0;
	CAMERA_MODE = MODE_RESET;
	CAMERA_CTRLCLOCK = 0;
}

int main(void) {
	test_start("Camera interface test");
	test_reset_values();
	test_dpll_request();
	test_data_interrupt();
	test_raz_fifo();
	test_dma_request();
	return test_finish();
}

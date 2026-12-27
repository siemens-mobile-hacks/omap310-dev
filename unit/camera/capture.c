#include <omap.h>
#include <camera/TCM8210MD.h>
#include <stopwatch.h>

#include "test.h"
#include "tcm8210md.h"

#define CAMERA_LINE				(1U << (CAMERA_IRQ - IRQ_L1(0)))
/* SPRU684 Table 6: THRESHOLD resets to 1. */
#define MODE_RESET				(1 << CAMERA_MODE_THRESHOLD_SHIFT)
/* TCM8210MD (A) image size format: VGA is 640 x 480 pixels, QVGA (z) 320 x 240, two bytes each. */
#define VGA_LINE_WORDS			(640 * 2 / 4)
#define VGA_LINES				480
#define VGA_WORDS				(VGA_LINE_WORDS * VGA_LINES)
#define QVGA_LINE_WORDS			(320 * 2 / 4)
#define QVGA_LINES				240
#define QVGA_WORDS				(QVGA_LINE_WORDS * QVGA_LINES)
/* SPRU684 Table 6: a threshold below the 128 FIFO words for the interrupt mode. */
#define CPU_THRESHOLD			16
/* TCM8210MD (A) data output timing chart: a frame is 1560 DCLK x 525 lines, 68 ms at the 12-MHz EXTCLK. */
#define FRAME_MS				69
/* The capture starts at the next frame and takes one more: three frame periods cover it. */
#define CAPTURE_MS				(3 * FRAME_MS)
/* TCM8210MD (A) data output timing chart: VD is high for 507 lines of 1560 DCLK, 65.9 ms at the 12-MHz EXTCLK. */
#define VD_HIGH_MIN_US			65400
#define VD_HIGH_MAX_US			66400
#define DMA_CH					0
/* TCM8210MD (A) data output: the blanking level is U = V = 0x80, Y = 0x00, sent U Y V Y (SPRU684 Figures 4, 5). */
#define BLANK_WORD				0x80008000
#define BLANK_WORD_SWAPPED		0x00800080

static uint32_t frame[VGA_WORDS];

static void camera_wait_ms(uint32_t ms) {
	stopwatch_t start = stopwatch_get();

	while (stopwatch_elapsed_ms(start) < ms);
}

/*
 * The SX1 Symbian camera driver: 30 fps with the PLL off, HD over the active pixels without synchronization codes, the
 * module output on in QVGA (z).
 */
static bool module_configure(void) {
	module_power_on();
	module_start();

	uint8_t frame_clock = TCM8210MD_FRAME_CLOCK_FPS_FPS_30 | TCM8210MD_FRAME_CLOCK_ACF_HZ_60;
	module_i2c_enable();
	bool is_set = module_write(TCM8210MD_FRAME_CLOCK, frame_clock) &&
		module_write(TCM8210MD_SYNC_CODE, TCM8210MD_SYNC_CODE_HSYNCSEL) &&
		module_write(TCM8210MD_OUTPUT_FORMAT, TCM8210MD_OUTPUT_FORMAT_PICSIZ_QVGA_ZOOM);
	module_i2c_disable();
	return is_set;
}

/* SPRU684 section 1.1.3: with CAM.LCLK stopped, RAZ_FIFO clears the FIFO and arms the autostart. */
static void camera_restart(uint32_t mode) {
	CAMERA_CTRLCLOCK = CAMERA_CTRLCLOCK_MCLK_EN | CAMERA_CTRLCLOCK_CAMEXCLK_EN;
	CAMERA_MODE = MODE_RESET | CAMERA_MODE_RAZ_FIFO;
	(void) CAMERA_IT_STATUS;
	CAMERA_MODE = mode;
	CAMERA_CTRLCLOCK = CAMERA_CTRLCLOCK_MCLK_EN | CAMERA_CTRLCLOCK_CAMEXCLK_EN | CAMERA_CTRLCLOCK_LCLK_EN;
}

static void camera_stop(void) {
	CAMERA_CTRLCLOCK = CAMERA_CTRLCLOCK_MCLK_EN | CAMERA_CTRLCLOCK_CAMEXCLK_EN;
	CAMERA_MODE = MODE_RESET | CAMERA_MODE_RAZ_FIFO;
	CAMERA_MODE = MODE_RESET;
}

/*
 * SPRU684 section 1.1.8: one DMA element per request, the threshold at one word. SPRU674 Table 20: CEN counts 16 bits,
 * so a DMA frame takes one line.
 */
static void camera_start_dma(uint16_t line_words, uint16_t lines) {
	uint32_t from = (uint32_t) &CAMERA_CAMDATA;
	uint32_t to = (uint32_t) frame;

	DMA_CSDP(DMA_CH) = DMA_CSDP_DATA_TYPE_S32 | DMA_CSDP_SRC_TIPB | DMA_CSDP_DST_EMIFF;
	DMA_CSSA_L(DMA_CH) = from;
	DMA_CSSA_U(DMA_CH) = from >> 16;
	DMA_CDSA_L(DMA_CH) = to;
	DMA_CDSA_U(DMA_CH) = to >> 16;
	DMA_CEN(DMA_CH) = line_words;
	DMA_CFN(DMA_CH) = lines;
	DMA_CCR(DMA_CH) = DMA_CCR_SRC_AMODE_CONSTANT | DMA_CCR_DST_AMODE_POST_INC | DMA_CCR_FS_ELEMENT |
		DMA_CCR_SYNC_CAMERA_RX | DMA_CCR_EN;
}

static bool camera_wait_for_dma_end(uint32_t timeout_ms) {
	stopwatch_t start = stopwatch_get();

	while (DMA_CCR(DMA_CH) & DMA_CCR_EN) {
		if (stopwatch_elapsed_ms(start) >= timeout_ms)
			return false;
	}
	return true;
}

static bool camera_frame_is(uint32_t words, uint32_t word) {
	for (uint32_t i = 0; i < words; i++) {
		if (frame[i] != word)
			return false;
	}
	return true;
}

/* SPRU684 sections 1.1.2 and 1.1.8: the capture starts at CAM.VS; the DMA moves the frame word by word. */
static void test_dma_frame(void) {
	test_category("Frame by DMA");
	camera_restart(MODE_RESET | CAMERA_MODE_DMA);
	camera_start_dma(QVGA_LINE_WORDS, QVGA_LINES);
	test_check("frame moved", camera_wait_for_dma_end(CAPTURE_MS));
	test_check("U Y V Y in bits 31:0", camera_frame_is(QVGA_WORDS, BLANK_WORD));
	DMA_CCR(DMA_CH) = 0;
	camera_stop();
}

/* SPRU684 Figure 5: ORDERCAMD swaps the bytes of each pair. */
static void test_swapped_order(void) {
	test_category("Swapped byte order");
	camera_restart(MODE_RESET | CAMERA_MODE_DMA | CAMERA_MODE_ORDERCAMD);
	camera_start_dma(QVGA_LINE_WORDS, QVGA_LINES);
	test_check("frame moved", camera_wait_for_dma_end(CAPTURE_MS));
	test_check("Y U Y V in bits 31:0", camera_frame_is(QVGA_WORDS, BLANK_WORD_SWAPPED));
	DMA_CCR(DMA_CH) = 0;
	camera_stop();
}

/* TCM8210MD (A) image size format: PICSIZ = VGA gives the full 640 x 480 frame. */
static void test_vga_frame(void) {
	test_category("VGA frame");
	module_i2c_enable();
	test_check("PICSIZ VGA", module_write(TCM8210MD_OUTPUT_FORMAT, TCM8210MD_OUTPUT_FORMAT_PICSIZ_VGA));
	module_i2c_disable();
	camera_restart(MODE_RESET | CAMERA_MODE_DMA);
	camera_start_dma(VGA_LINE_WORDS, VGA_LINES);
	test_check("frame moved", camera_wait_for_dma_end(CAPTURE_MS));
	test_check("every word of the frame", camera_frame_is(VGA_WORDS, BLANK_WORD));
	DMA_CCR(DMA_CH) = 0;
	camera_stop();
	module_i2c_enable();
	test_check("PICSIZ QVGA (z)", module_write(TCM8210MD_OUTPUT_FORMAT, TCM8210MD_OUTPUT_FORMAT_PICSIZ_QVGA_ZOOM));
	module_i2c_disable();
}

/* SPRU684 sections 1.1.5 and 1.1.7: without DMA, EN_NIRQ signals THRESHOLD words in the FIFO; the MPU reads them. */
static void test_interrupt_mode(void) {
	test_category("Interrupt mode");
	bool are_words_read = true;

	IH_ITR(IH1) = ~CAMERA_LINE;
	camera_restart((CPU_THRESHOLD << CAMERA_MODE_THRESHOLD_SHIFT) | CAMERA_MODE_EN_NIRQ);
	test_check("interrupt", test_wait_for_flag(&IH_ITR(IH1), CAMERA_LINE, CAPTURE_MS));
	test_check("DATA_TRANSFER", CAMERA_IT_STATUS & CAMERA_IT_STATUS_DATA_TRANSFER);
	for (int i = 0; i < CPU_THRESHOLD; i++)
		are_words_read &= CAMERA_CAMDATA == BLANK_WORD;
	test_check("threshold words read", are_words_read);
	IH_ITR(IH1) = ~CAMERA_LINE;
	camera_stop();
	(void) CAMERA_IT_STATUS;
}

/* SPRU684 sections 1.1.1 and 1.1.7: a frame raises CAM.VS and, for every line, CAM.HS. */
static void test_sync_interrupts(void) {
	test_category("Sync interrupts");
	IH_ITR(IH1) = ~CAMERA_LINE;
	camera_restart(MODE_RESET | CAMERA_MODE_EN_V_UP);
	test_check("V_UP interrupt within a frame period", test_wait_for_flag(&IH_ITR(IH1), CAMERA_LINE, FRAME_MS + 1));
	test_check("V_UP", CAMERA_IT_STATUS & CAMERA_IT_STATUS_V_UP);
	IH_ITR(IH1) = ~CAMERA_LINE;

	CAMERA_MODE = MODE_RESET | CAMERA_MODE_EN_H_UP;
	(void) CAMERA_IT_STATUS;
	IH_ITR(IH1) = ~CAMERA_LINE;
	test_check("H_UP interrupt", test_wait_for_flag(&IH_ITR(IH1), CAMERA_LINE, FRAME_MS + 1));
	test_check("H_UP", CAMERA_IT_STATUS & CAMERA_IT_STATUS_H_UP);

	bool saw_vs = false;
	bool saw_hs = false;
	stopwatch_t start = stopwatch_get();
	while (stopwatch_elapsed_ms(start) < FRAME_MS && !(saw_vs && saw_hs)) {
		uint32_t status = CAMERA_STATUS;
		saw_vs |= (status & CAMERA_STATUS_VSTATUS) != 0;
		saw_hs |= (status & CAMERA_STATUS_HSTATUS) != 0;
	}
	test_check("VSTATUS seen high", saw_vs);
	test_check("HSTATUS seen high", saw_hs);
	IH_ITR(IH1) = ~CAMERA_LINE;
	camera_stop();
	(void) CAMERA_IT_STATUS;
}

/* SPRU684 section 1.1.7: V_UP and V_DOWN mark the edges of CAM.VS, which the module drives with VD. */
static void test_vsync_width(void) {
	test_category("CAM.VS width");
	camera_restart(MODE_RESET);
	(void) CAMERA_IT_STATUS;

	stopwatch_t start = stopwatch_get();
	while (!(CAMERA_IT_STATUS & CAMERA_IT_STATUS_V_UP) && stopwatch_elapsed_ms(start) < 2 * FRAME_MS);
	stopwatch_t vsync_start = stopwatch_get();
	while (!(CAMERA_IT_STATUS & CAMERA_IT_STATUS_V_DOWN) && stopwatch_elapsed_ms(vsync_start) < FRAME_MS);
	uint32_t vsync_us = stopwatch_elapsed_us(vsync_start);

	test_check("VD high time", vsync_us >= VD_HIGH_MIN_US && vsync_us <= VD_HIGH_MAX_US);
	camera_stop();
	(void) CAMERA_IT_STATUS;
}

/* SPRU684 sections 1.1.5 and 1.1.7: nobody reads, so the FIFO fills and FIFO_FULL is flagged. */
static void test_fifo_full(void) {
	test_category("FIFO full");
	IH_ITR(IH1) = ~CAMERA_LINE;
	camera_restart(MODE_RESET | CAMERA_MODE_EN_FIFO_FULL);
	test_check("FIFO_FULL interrupt", test_wait_for_flag(&IH_ITR(IH1), CAMERA_LINE, CAPTURE_MS));
	test_check("FIFO_FULL", CAMERA_IT_STATUS & CAMERA_IT_STATUS_FIFO_FULL);
	camera_stop();
	IH_ITR(IH1) = ~CAMERA_LINE;
	(void) CAMERA_IT_STATUS;
}

/* TCM8210MD (A) internal register table: SLEEPSW stops the module; no frame starts any more. */
static void test_module_sleep(void) {
	test_category("Module sleep");
	module_i2c_enable();
	test_check("SLEEPSW written", module_write(TCM8210MD_POWER, TCM8210MD_POWER_SLEEPSW));
	camera_restart(MODE_RESET);
	camera_wait_ms(2 * FRAME_MS);
	test_eq_u32("no V_UP while asleep", 0, CAMERA_IT_STATUS & CAMERA_IT_STATUS_V_UP);
	test_check("SLEEPSW cleared", module_write(TCM8210MD_POWER, 0));
	module_i2c_disable();
	camera_wait_ms(2 * FRAME_MS);
	test_check("V_UP after waking up", CAMERA_IT_STATUS & CAMERA_IT_STATUS_V_UP);
	camera_stop();
}

int main(void) {
	test_start("Camera capture test");
#ifdef BOARD_CAMERA_MODULE_TYPE_TCM8210MD
	if (test_check("module set up", module_configure())) {
		test_dma_frame();
		test_swapped_order();
		test_vga_frame();
		test_interrupt_mode();
		test_sync_interrupts();
		test_vsync_width();
		test_fifo_full();
		test_module_sleep();
	}
	module_power_off();
	CAMERA_GPIO = 0;
	CAMERA_CTRLCLOCK = 0;
#else
	test_skip("TCM8210MD", "the board has no TCM8210MD camera module");
#endif
	return test_finish();
}

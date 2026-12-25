#include <clock.h>
#include <omap.h>
#include <stopwatch.h>

#include "test.h"

#define LCDC_LINE				(1U << LCDC_IRQ)
#define DMA_LCD_LINE			(1U << DMA_LCD_IRQ)
/* clock_init() sets ARM_CKCTL.LCDDIV to 8. */
#define LCD_CK_HZ				(CLOCK_CK_GEN1_FREQ / 8)

/* A small TFT frame: 64 pixels and 16 pixel clocks for each of HSW, HFP and HBP, 16 lines and 12 blank lines. */
#define WIDTH					64
#define HEIGHT					16
#define H_BLANK_PCLKS			16
#define SYNC_LINES				4
#define BACK_PORCH_LINES		4
#define FRONT_PORCH_LINES		4
#define PCD						100
#define LINE_PCLKS				(WIDTH + 3 * H_BLANK_PCLKS)
#define FRAME_LINES				(SYNC_LINES + BACK_PORCH_LINES + HEIGHT + FRONT_PORCH_LINES)
/* SPRU675 Table 20: pixel clock = LCD_CK / PCD. */
#define LINE_US					((uint64_t) LINE_PCLKS * PCD * 1000000 / LCD_CK_HZ)
#define FRAME_US				(FRAME_LINES * LINE_US)
#define TIMEOUT_MS				100

/* SPRU675 Table 2: bits 14:12 of palette entry 0 select the pixel size, 1xx is 12 or 16 BPP. */
#define PALETTE_16BPP			0x4000
#define PALETTE_ENTRIES			16

/* SPRU674 Tables 26-29: the frame buffer addresses are 16-byte aligned. */
static uint16_t palette[PALETTE_ENTRIES] __attribute__((aligned(16)));
static uint16_t frame[WIDTH * HEIGHT] __attribute__((aligned(16)));

static bool lcdc_is_within(uint32_t elapsed_us, uint32_t expected_us) {
	return elapsed_us >= expected_us * 95 / 100 && elapsed_us <= expected_us * 105 / 100;
}

/* SPRU674 section 4.2.1: the frame buffer runs from the top address to the bottom address, both inclusive. */
static void lcdc_set_dma_frame(const uint16_t *buffer, size_t words) {
	uint32_t top = (uint32_t) buffer;
	uint32_t bottom = top + (words - 1) * 2;

	DMA_LCD_TOP_F1_L = top;
	DMA_LCD_TOP_F1_U = top >> 16;
	DMA_LCD_BOT_F1_L = bottom;
	DMA_LCD_BOT_F1_U = bottom >> 16;
}

static void lcdc_configure(void) {
	CLKM_ARM_IDLECT2 |= CLKM_ARM_IDLECT2_EN_LCDCK;
	LCDC_LcdTiming0 = ((WIDTH - 1) << LCDC_LcdTiming0_PPL_SHIFT) | ((H_BLANK_PCLKS - 1) << LCDC_LcdTiming0_HSW_SHIFT) |
		((H_BLANK_PCLKS - 1) << LCDC_LcdTiming0_HFP_SHIFT) | ((H_BLANK_PCLKS - 1) << LCDC_LcdTiming0_HBP_SHIFT);
	LCDC_LcdTiming1 = ((HEIGHT - 1) << LCDC_LcdTiming1_LPP_SHIFT) | ((SYNC_LINES - 1) << LCDC_LcdTiming1_VSW_SHIFT) |
		(FRONT_PORCH_LINES << LCDC_LcdTiming1_VFP_SHIFT) | (BACK_PORCH_LINES << LCDC_LcdTiming1_VBP_SHIFT);
	LCDC_LcdTiming2 = PCD << LCDC_LcdTiming2_PCD_SHIFT;
	palette[0] = PALETTE_16BPP;
}

static bool lcdc_wait_for_line(uint32_t line) {
	return test_wait_for_flag(&IH_ITR(IH1), line, TIMEOUT_MS);
}

static void lcdc_clear_line(uint32_t line) {
	IH_ITR(IH1) = ~line;
}

/* SPRU675 section 8.1: the controller completes the current frame after LCDEN is cleared, then sets Done. */
static bool lcdc_disable(void) {
	LCDC_LcdControl &= ~LCDC_LcdControl_LCDEN;
	return test_wait_for_flag(&LCDC_LcdStatus, LCDC_LcdStatus_Done, TIMEOUT_MS);
}

static void test_reset_values(void) {
	test_category("Reset values");
	test_eq_u32("LcdControl", 0, LCDC_LcdControl);
	test_eq_u32("LcdStatus", 0, LCDC_LcdStatus);
	test_eq_u32("DMA_LCD_CTRL", 0, DMA_LCD_CTRL);
}

/* SPRU675 section 8.1: in palette loading mode the loaded palette interrupt follows the palette fetch at VSYNC. */
static void test_palette_loading(void) {
	test_category("Palette loading");
	lcdc_set_dma_frame(palette, PALETTE_ENTRIES);
	lcdc_clear_line(LCDC_LINE);

	stopwatch_t start = stopwatch_get();
	LCDC_LcdControl = LCDC_LcdControl_LCDTFT_ACTIVE | LCDC_LcdControl_PLM_PALETTE | LCDC_LcdControl_LoadMask |
		LCDC_LcdControl_LCDEN;
	bool is_requested = lcdc_wait_for_line(LCDC_LINE);
	uint32_t elapsed_us = stopwatch_elapsed_us(start);

	test_check("request in IH1", is_requested);
	test_check("within the first frame", elapsed_us < FRAME_US);
	test_eq_u32("LcdStatus.PL", LCDC_LcdStatus_PL, LCDC_LcdStatus & LCDC_LcdStatus_PL);

	LCDC_LcdControl &= ~LCDC_LcdControl_LoadMask;
	test_check("Done after disabling", lcdc_disable());
	test_eq_u32("disabling clears PL", 0, LCDC_LcdStatus & LCDC_LcdStatus_PL);
}

/* SPRU674 section 4.2.1: the LCD channel sets FRAME_1_IT_COND at the bottom address, once per frame. */
static void test_frame_period(void) {
	test_category("Frame period");
	lcdc_set_dma_frame(frame, WIDTH * HEIGHT);
	/* The palette fetch above also reached the bottom address of its buffer. */
	DMA_LCD_CTRL;
	DMA_LCD_CTRL = DMA_LCD_CTRL_FRAME_IT_IE;
	lcdc_clear_line(DMA_LCD_LINE);
	LCDC_LcdControl = LCDC_LcdControl_LCDTFT_ACTIVE | LCDC_LcdControl_PLM_DATA | LCDC_LcdControl_LCDEN;

	test_check("first frame end", lcdc_wait_for_line(DMA_LCD_LINE));
	stopwatch_t start = stopwatch_get();
	test_eq_u32("FRAME_1_IT_COND", DMA_LCD_CTRL_FRAME_1_IT_COND, DMA_LCD_CTRL & DMA_LCD_CTRL_FRAME_1_IT_COND);
	test_eq_u32("reading clears the condition", 0, DMA_LCD_CTRL & DMA_LCD_CTRL_FRAME_1_IT_COND);

	lcdc_clear_line(DMA_LCD_LINE);
	bool is_requested = lcdc_wait_for_line(DMA_LCD_LINE);
	uint32_t elapsed_us = stopwatch_elapsed_us(start);

	test_check("next frame end", is_requested);
	test_check("one frame later", lcdc_is_within(elapsed_us, FRAME_US));
	DMA_LCD_CTRL;
	DMA_LCD_CTRL = 0;
}

/* SPRU675 Table 22: Done comes when the active frame has completed, with DoneMask as an interrupt. */
static void test_frame_done(void) {
	test_category("Frame done");
	LCDC_LcdControl |= LCDC_LcdControl_DoneMask;
	lcdc_clear_line(LCDC_LINE);

	stopwatch_t start = stopwatch_get();
	LCDC_LcdControl &= ~LCDC_LcdControl_LCDEN;
	test_eq_u32("Done waits for the frame end", 0, LCDC_LcdStatus & LCDC_LcdStatus_Done);
	bool is_requested = lcdc_wait_for_line(LCDC_LINE);
	uint32_t elapsed_us = stopwatch_elapsed_us(start);

	test_check("request in IH1", is_requested);
	test_check("within one frame", elapsed_us <= FRAME_US * 105 / 100);
	test_eq_u32("LcdStatus.Done", LCDC_LcdStatus_Done, LCDC_LcdStatus & LCDC_LcdStatus_Done);

	LCDC_LcdControl |= LCDC_LcdControl_LCDEN;
	test_eq_u32("enabling clears Done", 0, LCDC_LcdStatus & LCDC_LcdStatus_Done);
	LCDC_LcdControl &= ~LCDC_LcdControl_DoneMask;
	lcdc_disable();
}

/*
 * SPRU678A Table 11: EN_LCDCK = 0 stops LCD_CK. The controller keeps its state while the clock is stopped and goes on
 * with the same frame when it returns; the SX1 Symbian display driver stops LCD_CK two lines into every frame.
 */
static void test_stopped_clock(void) {
	test_category("Stopped LCD_CK");
	LCDC_LcdControl = LCDC_LcdControl_LCDTFT_ACTIVE | LCDC_LcdControl_PLM_DATA | LCDC_LcdControl_LCDEN;
	stopwatch_t start = stopwatch_get();
	LCDC_LcdControl &= ~LCDC_LcdControl_LCDEN;
	while (stopwatch_elapsed_us(start) < FRAME_US / 2);
	CLKM_ARM_IDLECT2 &= ~CLKM_ARM_IDLECT2_EN_LCDCK;
	uint32_t remaining_us = FRAME_US - stopwatch_elapsed_us(start);

	stopwatch_t stop = stopwatch_get();
	while (stopwatch_elapsed_us(stop) < 2 * FRAME_US);
	start = stopwatch_get();
	CLKM_ARM_IDLECT2 |= CLKM_ARM_IDLECT2_EN_LCDCK;
	bool is_done = test_wait_for_flag(&LCDC_LcdStatus, LCDC_LcdStatus_Done, TIMEOUT_MS);
	uint32_t elapsed_us = stopwatch_elapsed_us(start);

	test_check("Done after the clock returns", is_done);
	test_check("after the rest of the frame", lcdc_is_within(elapsed_us, remaining_us));
}

int main(void) {
	test_start("LCDC test");
	test_reset_values();
	lcdc_configure();
	test_palette_loading();
	test_frame_period();
	test_frame_done();
	test_stopped_clock();
	return test_finish();
}

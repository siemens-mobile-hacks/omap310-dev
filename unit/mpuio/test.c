#include <omap.h>
#include <stopwatch.h>

#include "test.h"

#define KBD_LINE				(1U << (MPUIO_KBD_IRQ - IRQ_L2(0)))
#define GPIO_LINE				(1U << (MPUIO_GPIO_IRQ - IRQ_L2(0)))
#define OSC32K_PERIOD_US		31
#define TIMEOUT_MS				10
/* SPRU679A Table 14 */
#define IO_CNTL_RESET			0xFFFF

/* MPUIO2 has a pulldown (SPRS197D Table 2-3) that CONF_PDEN_ARMIO_2_R enables at its reset value 0. */
#define PIN						2
#define PIN_BIT					(1U << PIN)
/* MPUIO6 shares W11 with MMC.DAT3, whose pullup keeps it high. */
#define HIGH_PIN_BIT			(1U << 6)
#define MMC_DAT3_MPUIO6			2
/* GPIO14 shares N21 with KB.R[6]; the pulldown of the pin holds the row low like a pressed key. */
#define KB_R6_MODE				1
#define DEBOUNCING_STEPS		10

/* SPRU679A section 2.5: edge detection runs on the 32-kHz clock, so the high level has to last some periods. */
static void mpuio_drive_pin_high(void) {
	MPUIO_OUTPUT_REG |= PIN_BIT;
	MPUIO_IO_CNTL &= ~PIN_BIT;
	stopwatch_t start = stopwatch_get();
	while (stopwatch_elapsed_us(start) < 3 * OSC32K_PERIOD_US);
}

/* The pin stops driving high and its pulldown pulls it low: a falling edge (SPRU679A Table 18 at reset). */
static void mpuio_release_pin(void) {
	MPUIO_IO_CNTL |= PIN_BIT;
}

static bool mpuio_wait_for_gpio_line(void) {
	return test_wait_for_flag(&IH_ITR(IH2), GPIO_LINE, TIMEOUT_MS);
}

static void mpuio_clear_gpio_requests(void) {
	MPUIO_GPIO_INT;
	IH_ITR(IH2) = ~GPIO_LINE;
}

static void test_reset_values(void) {
	test_category("Reset values");
	test_eq_u32("IO_CNTL", IO_CNTL_RESET, MPUIO_IO_CNTL);
	test_eq_u32("KBC_REG", 0, MPUIO_KBC_REG);
	test_eq_u32("GPIO_EVENT_MODE_REG", 0, MPUIO_GPIO_EVENT_MODE_REG);
	test_eq_u32("GPIO_INT_EDGE_REG", 0, MPUIO_GPIO_INT_EDGE_REG);
	test_eq_u32("KBD_MASKIT", 0, MPUIO_KBD_MASKIT);
	test_eq_u32("GPIO_MASKIT", 0, MPUIO_GPIO_MASKIT);
	test_eq_u32("GPIO_DEBOUNCING_REG", 0, MPUIO_GPIO_DEBOUNCING_REG);
#ifdef BOARD_GPIO_PULL_RESISTORS_A_KB0_SOFIA_SOF_VDD_IO
	test_eq_u32("KBR_LATCH reads the row pullups", MPUIO_KBR_LATCH_KBR_LATCH, MPUIO_KBR_LATCH);
	test_eq_u32("KBD_INT without a key", 0, MPUIO_KBD_INT);
#endif
}

/*
 * SPRU679A section 2.3: a low row requests the keyboard interrupt after one 32-kHz period.
 * SPRU679A Table 19 gives KBD_INT as active low, but the SX1 Symbian keypad interrupt handler (50041718) scans the
 * matrix only when the bit reads 1.
 */
static void test_keyboard_interrupt(void) {
	test_category("Keyboard interrupt");
	uint32_t mux = CONFIG_FUNC_MUX_CTRL_6;
	IH_ITR(IH2) = ~KBD_LINE;

	stopwatch_t start = stopwatch_get();
	CONFIG_FUNC_MUX_CTRL_6 = (mux & ~CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_14_R) |
		(KB_R6_MODE << CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_14_R_SHIFT);
	bool is_requested = test_wait_for_flag(&IH_ITR(IH2), KBD_LINE, TIMEOUT_MS);
	uint32_t elapsed_us = stopwatch_elapsed_us(start);

	test_check("request in IH2", is_requested);
	test_check("after the 32-kHz filter", elapsed_us >= OSC32K_PERIOD_US * 9 / 10);
	test_eq_u32("KBD_INT is active high", MPUIO_KBD_INT_KBD_INT, MPUIO_KBD_INT);

	MPUIO_KBD_MASKIT = MPUIO_KBD_MASKIT_KBD_MASKIT;
	test_eq_u32("KBD_MASKIT masks the interrupt", 0, MPUIO_KBD_INT);
	MPUIO_KBD_MASKIT = 0;

	/* SPRS197D Table 2-3: a deselected KB.R[6] input reads 1. */
	CONFIG_FUNC_MUX_CTRL_6 = mux;
	start = stopwatch_get();
	while ((MPUIO_KBD_INT & MPUIO_KBD_INT_KBD_INT) != 0 && stopwatch_elapsed_ms(start) < TIMEOUT_MS);
	test_eq_u32("released with the row", 0, MPUIO_KBD_INT);
}

static void test_gpio_interrupt(void) {
	test_category("GPIO interrupt");
	mpuio_drive_pin_high();
	mpuio_clear_gpio_requests();
	mpuio_release_pin();
	test_check("request in IH2", mpuio_wait_for_gpio_line());
	test_eq_u32("INPUT_LATCH reads the pin low", 0, MPUIO_INPUT_LATCH & PIN_BIT);
	test_eq_u32("GPIO_INT", PIN_BIT, MPUIO_GPIO_INT);
	test_eq_u32("reading GPIO_INT clears it", 0, MPUIO_GPIO_INT);
}

/* SPRU679A section 2.6: a masked event stays and requests the interrupt once unmasked. */
static void test_masked_event(void) {
	test_category("Masked event");
	mpuio_drive_pin_high();
	mpuio_clear_gpio_requests();
	MPUIO_GPIO_MASKIT = PIN_BIT;
	mpuio_release_pin();
	stopwatch_t start = stopwatch_get();
	while (stopwatch_elapsed_ms(start) < 1);

	test_eq_u32("masked GPIO_INT reads 0", 0, MPUIO_GPIO_INT);
	MPUIO_GPIO_MASKIT = 0;
	test_check("request after unmasking", mpuio_wait_for_gpio_line());
	test_eq_u32("event kept", PIN_BIT, MPUIO_GPIO_INT);
}

/* SPRU679A Table 23: an edge counts after the debouncing time in 31-us steps. */
static void test_debouncing(void) {
	test_category("Debouncing");
	mpuio_drive_pin_high();
	MPUIO_GPIO_DEBOUNCING_REG = DEBOUNCING_STEPS;
	mpuio_clear_gpio_requests();

	stopwatch_t start = stopwatch_get();
	mpuio_release_pin();
	bool is_requested = mpuio_wait_for_gpio_line();
	uint32_t elapsed_us = stopwatch_elapsed_us(start);

	test_check("request in IH2", is_requested);
	test_check("after the debouncing time", elapsed_us >= DEBOUNCING_STEPS * OSC32K_PERIOD_US * 9 / 10);
	MPUIO_GPIO_INT;
	MPUIO_GPIO_DEBOUNCING_REG = 0;
}

/* SPRU679A section 2.7: in event mode an edge of the selected pin latches the inputs. */
static void test_event_capture(void) {
	test_category("Event capture");
	uint32_t mux = CONFIG_FUNC_MUX_CTRL_D;
	CONFIG_FUNC_MUX_CTRL_D = (mux & ~CONFIG_FUNC_MUX_CTRL_D_CONF_MMC_DAT3_R) |
		(MMC_DAT3_MPUIO6 << CONFIG_FUNC_MUX_CTRL_D_CONF_MMC_DAT3_R_SHIFT);
	MPUIO_GPIO_EVENT_MODE_REG = MPUIO_GPIO_EVENT_MODE_REG_SET_GPIO_EVENT_MODE |
		(PIN << MPUIO_GPIO_EVENT_MODE_REG_PIN_SELECT_SHIFT);
	mpuio_drive_pin_high();
	mpuio_clear_gpio_requests();
	mpuio_release_pin();
	test_check("request in IH2", mpuio_wait_for_gpio_line());

	uint32_t latch = MPUIO_GPIO_LATCH_REG;
	test_eq_u32("latch holds the low pin", 0, latch & PIN_BIT);
	test_eq_u32("latch holds the high pin", HIGH_PIN_BIT, latch & HIGH_PIN_BIT);
	MPUIO_GPIO_INT;
	MPUIO_GPIO_EVENT_MODE_REG = 0;
	CONFIG_FUNC_MUX_CTRL_D = mux;
}

int main(void) {
	test_start("MPUIO test");
	test_reset_values();
	test_keyboard_interrupt();
	test_gpio_interrupt();
	test_masked_event();
	test_debouncing();
	test_event_capture();
	return test_finish();
}

#include <clock.h>
#include <console.h>
#include <omap.h>
#include <stopwatch.h>
#include <uart.h>

#include "test.h"

/* TIMER1 is the stopwatch; TIMER2 and the watchdog in timer mode wake the MPU. */
#define WAKE_TIMER				TIMER2
#define WAKE_TIMER_LINE			(1U << TIMER2_IRQ)
#define WDT_LINE				(1U << WDT_IRQ)
#define IDLE_MS					2
#define IDLE_TICKS				(STOPWATCH_TICKS_PER_MS * IDLE_MS)
/* MPUWD_CK is CLKIN / 14 (SPRU678A Figure 5), divided by 2 with PTV = 0. */
#define WDT_TICKS_PER_MS		(CLKIN_FREQ / 14 / 2 / 1000)
#define GAUGING_MS				10
#define OSC32K_FREQ				32768
#define CK_GEN1_PER_CLKIN		(CLOCK_CK_GEN1_FREQ / CLKIN_FREQ)
#define DPLL_TIMER_TICKS		(CLKIN_FREQ / 1000 * CK_GEN1_PER_CLKIN / 2 * GAUGING_MS)
#define LOCK_TIMEOUT_MS			10

/* TIMER32K runs from the always-on 32-kHz oscillator and reaches IH1 through IH2. */
#define TIMER32K_LINE			(1U << (TIMER32K_IRQ - IRQ_L2(0)))
#define IH2_LINE				(1U << IH2_IRQ)
#define SLEEP_32K_TICKS			328
#define OSC1_SETUP_32K_TICKS	328
#define SLEEP_TOLERANCE_32K		4
#define TCR_SYNC_US				(1000000 / OSC32K_FREQ + 1)
#define CHIP_IDLE_CLOCK_STOPS	(CLKM_ARM_IDLECT1_IDLWDT_ARM | CLKM_ARM_IDLECT1_IDLXORP_ARM | \
	CLKM_ARM_IDLECT1_IDLPER_ARM | CLKM_ARM_IDLECT1_IDLIF_ARM | CLKM_ARM_IDLECT1_IDLDPLL_ARM | \
	CLKM_ARM_IDLECT1_IDLTIM_ARM)

#define UART					UART2
#define UART_INDEX				1
#define UART_BAUD_RATE			115200
#define UART_FRAME_BITS			10
#define UART_BYTES				16
#define UART_TIME_12M_US		(UART_BYTES * UART_FRAME_BITS * 1000000 / UART_BAUD_RATE)
#define UART_TIMEOUT_MS			100

static const uint32_t TIMER_RUN = TIMER_CNTL_TIMER_ST_START | TIMER_CNTL_TIMER_CLOCK_ENABLE;

static bool is_within_percent(uint32_t value, uint32_t expected, uint32_t percent) {
	uint32_t tolerance = expected / 100 * percent;
	return value + tolerance >= expected && value <= expected + tolerance;
}

static void wait_ms(uint32_t ms) {
	stopwatch_t start = stopwatch_get();
	while (stopwatch_elapsed_ms(start) < ms);
}

static void wait_us(uint32_t us) {
	stopwatch_t start = stopwatch_get();
	while (stopwatch_elapsed_us(start) < us);
}

static void ih_unmask(uint32_t ih, uint32_t line) {
	IH_ITR(ih) = ~line;
	IH_MIR(ih) &= ~line;
}

static void ih_release(uint32_t ih, uint32_t line) {
	IH_MIR(ih) |= line;
	IH_ITR(ih) = ~line;
	IH_CONTROL_REG(ih) = IH_CONTROL_REG_NEW_IRQ_AGR;
}

static uint32_t ulpd_read_counter_32k(void) {
	return (ULPD_COUNTER_32_MSB << 16) | ULPD_COUNTER_32_LSB;
}

static uint32_t ulpd_read_counter_hi_freq(void) {
	return (ULPD_COUNTER_HIGH_FREQ_MSB << 16) | ULPD_COUNTER_HIGH_FREQ_LSB;
}

static void test_gauging(void) {
	test_category("ULPD gauging");
	ULPD_GAUGING_CTRL_REG = ULPD_GAUGING_CTRL_REG_GAUGING_EN;
	wait_ms(GAUGING_MS);
	ULPD_GAUGING_CTRL_REG = 0;

	test_eq_u32("end of gauging", ULPD_IT_STATUS_REG_IT_GAUGING, ULPD_IT_STATUS_REG);
	test_eq_u32("status read clears it", 0, ULPD_IT_STATUS_REG);

	uint32_t count_32k = ulpd_read_counter_32k();
	uint32_t count_hi_freq = ulpd_read_counter_hi_freq();
	test_check("32-kHz periods of the window", is_within_percent(count_32k, OSC32K_FREQ * GAUGING_MS / 1000, 2));
	test_check("OSC1 periods per 32-kHz period",
		is_within_percent(count_hi_freq, (uint64_t) count_32k * CLKIN_FREQ / OSC32K_FREQ, 1));
}

/* SPRU678A section 4.1.1: a CTL_REG write leaves lock mode at once, then the DPLL locks again. */
static void test_dpll1_relock(void) {
	test_category("DPLL1 lock sequence");
	DPLL1_CTL_REG = DPLL1_CTL_REG;
	test_eq_u32("bypass mode right after the write", 0, DPLL1_CTL_REG & DPLL1_CTL_REG_LOCK);
	stopwatch_t start = stopwatch_get();
	while (!(DPLL1_CTL_REG & DPLL1_CTL_REG_LOCK) && stopwatch_elapsed_ms(start) < LOCK_TIMEOUT_MS);
	test_check("lock mode again", DPLL1_CTL_REG & DPLL1_CTL_REG_LOCK);
}

/* ARM_TIMXO feeds the MPU timers from CK_GEN1; the gauging counter measures the same window in OSC1 periods. */
static void test_dpll1_rate(void) {
	test_category("CK_GEN1 rate");
	TIMER_LOAD_TIM(WAKE_TIMER) = 0xFFFFFFFF;
	TIMER_CNTL_TIMER(WAKE_TIMER) = TIMER_RUN | TIMER_CNTL_TIMER_PTV_DIV2;
	CLKM_ARM_CKCTL |= CLKM_ARM_CKCTL_ARM_TIMXO_CK_GEN1;

	uint32_t start = TIMER_READ_TIM(WAKE_TIMER);
	ULPD_GAUGING_CTRL_REG = ULPD_GAUGING_CTRL_REG_GAUGING_EN;
	while (start - TIMER_READ_TIM(WAKE_TIMER) < DPLL_TIMER_TICKS);
	ULPD_GAUGING_CTRL_REG = 0;

	CLKM_ARM_CKCTL &= ~CLKM_ARM_CKCTL_ARM_TIMXO;
	TIMER_CNTL_TIMER(WAKE_TIMER) = 0;
	(void) ULPD_IT_STATUS_REG;

	uint32_t expected_hi_freq = DPLL_TIMER_TICKS * 2 / CK_GEN1_PER_CLKIN;
	test_check("CK_GEN1 = CLKIN * 13", is_within_percent(ulpd_read_counter_hi_freq(), expected_hi_freq, 1));
}

static void wake_timer_start(void) {
	TIMER_LOAD_TIM(WAKE_TIMER) = IDLE_TICKS;
	TIMER_CNTL_TIMER(WAKE_TIMER) = TIMER_RUN | TIMER_CNTL_TIMER_PTV_DIV2;
	ih_unmask(IH1, WAKE_TIMER_LINE);
}

/* SPRU678A Figure 12: the MPU keeps running for some cycles after the SETARM_IDLE write. */
static void mpu_idle(void) {
	CLKM_ARM_IDLECT1 |= CLKM_ARM_IDLECT1_SETARM_IDLE;
	for (volatile int i = 0; i < 16; i++);
}

static void mpu_wait_for_interrupt(void) {
	__asm__ volatile("mcr p15, 0, %0, c7, c0, 4" : : "r" (0) : "memory");
}

static void test_setarm_idle(void) {
	test_category("SETARM_IDLE");
	wake_timer_start();
	stopwatch_t start = stopwatch_get();
	mpu_idle();
	uint32_t elapsed = stopwatch_get() - start;
	ih_release(IH1, WAKE_TIMER_LINE);
	TIMER_CNTL_TIMER(WAKE_TIMER) = 0;

	test_check("MPU sleeps until the timer interrupt", elapsed >= IDLE_TICKS);
	test_eq_u32("interrupt clears SETARM_IDLE", 0, CLKM_ARM_IDLECT1 & CLKM_ARM_IDLECT1_SETARM_IDLE);
}

static void test_wait_for_interrupt(void) {
	test_category("Wait for interrupt");
	wake_timer_start();
	stopwatch_t start = stopwatch_get();
	mpu_wait_for_interrupt();
	uint32_t elapsed = stopwatch_get() - start;
	ih_release(IH1, WAKE_TIMER_LINE);
	TIMER_CNTL_TIMER(WAKE_TIMER) = 0;

	test_check("MPU sleeps until the timer interrupt", elapsed >= IDLE_TICKS);
}

/* SPRU678A Table 10: IDLTIM_ARM stops the MPU timers in idle mode; the watchdog timer keeps running. */
static void test_idle_stops_timers(void) {
	test_category("IDLTIM_ARM");
	uint16_t idlect1 = CLKM_ARM_IDLECT1;
	CLKM_ARM_IDLECT2 |= CLKM_ARM_IDLECT2_EN_WDTCK;
	CLKM_ARM_IDLECT1 = idlect1 | CLKM_ARM_IDLECT1_IDLTIM_ARM;

	WDT_CNTL_TIMER = 0;
	WDT_LOAD_TIM = WDT_TICKS_PER_MS * IDLE_MS;
	WDT_CNTL_TIMER = WDT_CNTL_TIMER_ST_START;
	ih_unmask(IH1, WDT_LINE);

	stopwatch_t start = stopwatch_get();
	mpu_idle();
	uint32_t elapsed = stopwatch_get() - start;
	ih_release(IH1, WDT_LINE);
	WDT_CNTL_TIMER = 0;
	CLKM_ARM_IDLECT1 = idlect1;

	test_check("MPU timer stopped while the MPU slept", elapsed < IDLE_TICKS / 2);
}

/*
 * SPRU678A sections 3.4 and 3.6: with every MPU clock stopped in idle mode the chip idles; TIMER32K wakes it.
 * Returns the 32-kHz periods from the start of TIMER32K to the first MPU access after the wake-up.
 */
static uint32_t chip_sleep(void) {
	uint16_t idlect1 = CLKM_ARM_IDLECT1;

	uart_flush(CONSOLE_UART);
	TIMER32K_TVR = SLEEP_32K_TICKS;
	TIMER32K_CR = TIMER32K_CR_ARL_AUTORELOAD | TIMER32K_CR_IT_ENA | TIMER32K_CR_TSS_START;
	ih_unmask(IH2, TIMER32K_LINE);
	ih_unmask(IH1, IH2_LINE);

	uint32_t start = TIMER32K_TCR;
	CLKM_ARM_IDLECT1 = idlect1 | CHIP_IDLE_CLOCK_STOPS;
	mpu_idle();
	/* SPRU682A Table 18: TCR is valid one 32-kHz period after MPUXOR_CK restarts. */
	wait_us(TCR_SYNC_US);
	uint32_t end = TIMER32K_TCR;

	CLKM_ARM_IDLECT1 = idlect1;
	TIMER32K_CR = TIMER32K_CR_ARL_AUTORELOAD;
	ih_release(IH2, TIMER32K_LINE);
	ih_release(IH1, IH2_LINE);
	return start + (SLEEP_32K_TICKS + 1 - end);
}

/* SPRU678A section 3.6.7: from deep sleep the ULPD restarts OSC1 and waits SETUP_ULPD1 32-kHz periods. */
static void test_deep_sleep(void) {
	test_category("Deep sleep");
	ULPD_SETUP_ANALOG_CELL3_ULPD1_REG = OSC1_SETUP_32K_TICKS;
	uint32_t elapsed = chip_sleep();

	test_check("wake-up waits for the OSC1 setup",
		elapsed + SLEEP_TOLERANCE_32K >= SLEEP_32K_TICKS + OSC1_SETUP_32K_TICKS &&
		elapsed <= SLEEP_32K_TICKS + OSC1_SETUP_32K_TICKS + SLEEP_TOLERANCE_32K);
	test_eq_u32("CHIP_IDLE released", 0, ULPD_STATUS_REQ_REG & ULPD_STATUS_REQ_REG_CHIP_IDLE);
}

/* SPRU678A section 3.6.5: a clock request keeps OSC1 running, so the chip wakes up without the setup time. */
static void test_big_sleep(void) {
	test_category("Big sleep");
	ULPD_SOFT_REQ_REG |= ULPD_SOFT_REQ_REG_SOFT_COM_REQ;
	uint32_t elapsed = chip_sleep();
	ULPD_SOFT_REQ_REG &= ~ULPD_SOFT_REQ_REG_SOFT_COM_REQ;

	test_check("wake-up without the OSC1 setup",
		elapsed + SLEEP_TOLERANCE_32K >= SLEEP_32K_TICKS && elapsed <= SLEEP_32K_TICKS + SLEEP_TOLERANCE_32K);
}

/*
 * SPRU676 Figure 5: the MPU TIPB side of a UART runs on MPUXOR_CK (CLKIN_MPU). Without it the access never ends,
 * and the bridge aborts it on time-out (SPRU671 section 10.3).
 */
static void test_uart_interface_clock(void) {
	test_category("UART interface clock");
	uint16_t idlect2 = CLKM_ARM_IDLECT2;

	uart_flush(CONSOLE_UART);
	CLKM_ARM_IDLECT2 = idlect2 & ~CLKM_ARM_IDLECT2_EN_XORPCK;
	bool is_aborted_without_clock = test_is_read_aborted(&UART_LSR(UART));
	CLKM_ARM_IDLECT2 = idlect2;
	bool is_aborted_with_clock = test_is_read_aborted(&UART_LSR(UART));

	test_check("access aborts without MPUXOR_CK", is_aborted_without_clock);
	test_check("access completes with MPUXOR_CK", !is_aborted_with_clock);
}

/*
 * SPRU680 section 1.3: the MPU TIPB side of the MMC/SD controller runs on PERCLK, CK_GEN1 divided by PERDIV, which
 * runs free while the system is awake; SPRU678A Figure 5: EN_PERCK gates MPUPER_CK to McBSP2 and the FAC only.
 */
static void test_mmc_interface_clock(void) {
	test_category("MMC/SD interface clock");
	uint16_t idlect2 = CLKM_ARM_IDLECT2;

	CLKM_ARM_IDLECT2 = idlect2 & ~CLKM_ARM_IDLECT2_EN_PERCK;
	bool is_aborted = test_is_read16_aborted((const volatile uint16_t *) &MMC_CON);
	CLKM_ARM_IDLECT2 = idlect2;

	test_check("access completes without EN_PERCK", !is_aborted);
}

/* SPRU676 section 2.4: a UART that the TIPB switch does not give to the MPU does not answer on the MPU TIPB. */
static void test_uart_tipb_switch(void) {
	test_category("UART TIPB switch");
	UART_TIPB_SWITCH_RHSW_ARM_CNF(UART_INDEX) = UART_TIPB_SWITCH_RHSW_ARM_CNF_ARM_PERIPH_LOCK_NO_LOCK;
	bool is_aborted_unlocked = test_is_read_aborted(&UART_LSR(UART));
	UART_TIPB_SWITCH_RHSW_ARM_CNF(UART_INDEX) = UART_TIPB_SWITCH_RHSW_ARM_CNF_ARM_PERIPH_LOCK_LOCK;
	bool is_aborted_locked = test_is_read_aborted(&UART_LSR(UART));

	test_check("access aborts without the MPU lock", is_aborted_unlocked);
	test_check("access completes with the MPU lock", !is_aborted_locked);
}

static bool uart_loopback(uint32_t *elapsed_us) {
	uart_init(UART, UART_BAUD_RATE);
	UART_MCR(UART) |= UART_MCR_LOOPBACK_EN;

	stopwatch_t start = stopwatch_get();
	for (uint32_t i = 0; i < UART_BYTES; i++)
		UART_THR(UART) = i;
	for (uint32_t i = 0; i < UART_BYTES; i++) {
		while (!uart_has_rx_data(UART)) {
			if (stopwatch_elapsed_ms(start) >= UART_TIMEOUT_MS)
				return false;
		}
		UART_RHR(UART);
	}
	*elapsed_us = stopwatch_elapsed_us(start);
	return true;
}

/* SPRU676 section 2.2: CONF_MOD_UART2_CLK_MODE_R selects the 48-MHz clock, which UART2 requests from the ULPD. */
static void test_uart_48m(void) {
	test_category("UART2 48-MHz clock");
	/* SPRU671 section 14.2: MOD_CONF_CTRL_0 acts only in native mode. */
	CONFIG_COMP_MODE_CTRL_0 = 0;
	CONFIG_MOD_CONF_CTRL_0 |= CONFIG_MOD_CONF_CTRL_0_CONF_MOD_UART2_CLK_MODE_R;
	test_eq_u32("no request in compatibility mode", 0, ULPD_STATUS_REQ_REG & ULPD_STATUS_REQ_REG_UART2_DPLL_REQ);
	CONFIG_COMP_MODE_CTRL_0 = CONFIG_COMP_MODE_CTRL_0_CONF_COMPATIBILITY_R_NATIVE_MODE;
	test_check("UART2 DPLL request", ULPD_STATUS_REQ_REG & ULPD_STATUS_REQ_REG_UART2_DPLL_REQ);

	uint32_t elapsed_us = 0;
	test_check("loopback received", uart_loopback(&elapsed_us));
	test_check("four times faster than with 12 MHz", is_within_percent(elapsed_us, UART_TIME_12M_US / 4, 10));

	CONFIG_MOD_CONF_CTRL_0 &= ~CONFIG_MOD_CONF_CTRL_0_CONF_MOD_UART2_CLK_MODE_R;
	test_eq_u32("request released", 0, ULPD_STATUS_REQ_REG & ULPD_STATUS_REQ_REG_UART2_DPLL_REQ);
	UART_MDR1(UART) = UART_MDR1_MODE_SELECT_DISABLE;
}

int main(void) {
	test_start("Clock tree test");
	test_gauging();
	test_dpll1_relock();
	test_dpll1_rate();
	test_setarm_idle();
	test_wait_for_interrupt();
	test_idle_stops_timers();
	test_deep_sleep();
	test_big_sleep();
	test_uart_48m();
	test_uart_interface_clock();
	test_uart_tipb_switch();
	test_mmc_interface_clock();
	return test_finish();
}

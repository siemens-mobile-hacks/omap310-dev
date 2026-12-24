#include <omap.h>
#include <stopwatch.h>

#include "test.h"

/* TIMER1 is the stopwatch of the BSL; both timers count CLKIN / 2 with PTV = 0 (SPRU682A Table 2). */
#define TIMER			TIMER2
#define TIMER_LINE		(1U << TIMER2_IRQ)
#define MEASURE_TICKS	(STOPWATCH_TICKS_PER_MS * 10)
#define LOAD_VALUE		0x00100000
#define SHORT_LOAD		1000
#define TICK_TOLERANCE	64

static const uint32_t TIMER_RUN = TIMER_CNTL_TIMER_ST_START | TIMER_CNTL_TIMER_CLOCK_ENABLE;

static void timer_stop(void) {
	TIMER_CNTL_TIMER(TIMER) = 0;
}

static uint32_t timer_count_during(uint32_t stopwatch_ticks) {
	uint32_t start = TIMER_READ_TIM(TIMER);
	stopwatch_t begin = stopwatch_get();
	while (stopwatch_get() - begin < stopwatch_ticks);
	return start - TIMER_READ_TIM(TIMER);
}

static bool is_near(uint32_t value, uint32_t expected) {
	return value + TICK_TOLERANCE >= expected && value <= expected + TICK_TOLERANCE;
}

static void test_reset_values(void) {
	test_category("Reset values");
	test_eq_u32("CNTL_TIMER", 0, TIMER_CNTL_TIMER(TIMER));
}

static void test_start_loads(void) {
	test_category("Start loads LOAD_TIM");
	timer_stop();
	TIMER_LOAD_TIM(TIMER) = LOAD_VALUE;
	TIMER_CNTL_TIMER(TIMER) = TIMER_RUN | TIMER_CNTL_TIMER_PTV_DIV2;
	uint32_t value = TIMER_READ_TIM(TIMER);
	test_check("counts down from LOAD_TIM", value <= LOAD_VALUE && value + TICK_TOLERANCE >= LOAD_VALUE);
	timer_stop();
}

static void test_rate(void) {
	test_category("Rate");
	TIMER_LOAD_TIM(TIMER) = 0xFFFFFFFF;
	TIMER_CNTL_TIMER(TIMER) = TIMER_RUN | TIMER_CNTL_TIMER_AR_AUTORELOAD | TIMER_CNTL_TIMER_PTV_DIV2;
	test_check("PTV DIV2 counts CLKIN / 2", is_near(timer_count_during(MEASURE_TICKS), MEASURE_TICKS));
	timer_stop();

	TIMER_CNTL_TIMER(TIMER) = TIMER_RUN | TIMER_CNTL_TIMER_AR_AUTORELOAD | TIMER_CNTL_TIMER_PTV_DIV8;
	test_check("PTV DIV8 counts CLKIN / 8", is_near(timer_count_during(MEASURE_TICKS), MEASURE_TICKS / 4));
	timer_stop();
}

static void test_stop_keeps_value(void) {
	test_category("Stop keeps the counter");
	TIMER_LOAD_TIM(TIMER) = LOAD_VALUE;
	TIMER_CNTL_TIMER(TIMER) = TIMER_RUN | TIMER_CNTL_TIMER_PTV_DIV2;
	timer_count_during(MEASURE_TICKS);
	timer_stop();
	test_eq_u32("counter does not move while stopped", 0, timer_count_during(MEASURE_TICKS));
}

static void test_one_shot(void) {
	test_category("One-shot passes through 0");
	IH_ITR(IH1) = ~TIMER_LINE;
	TIMER_LOAD_TIM(TIMER) = SHORT_LOAD;
	TIMER_CNTL_TIMER(TIMER) = TIMER_RUN | TIMER_CNTL_TIMER_PTV_DIV2;
	test_check("interrupt request in IH1 ITR", test_wait_for_flag(&IH_ITR(IH1), TIMER_LINE, 10));
	test_eq_u32("stopped at 0", 0, TIMER_READ_TIM(TIMER));
	timer_stop();
}

static void test_autoreload(void) {
	test_category("Autoreload");
	TIMER_LOAD_TIM(TIMER) = SHORT_LOAD;
	TIMER_CNTL_TIMER(TIMER) = TIMER_RUN | TIMER_CNTL_TIMER_AR_AUTORELOAD | TIMER_CNTL_TIMER_PTV_DIV2;
	IH_ITR(IH1) = ~TIMER_LINE;
	test_check("first interrupt", test_wait_for_flag(&IH_ITR(IH1), TIMER_LINE, 10));
	IH_ITR(IH1) = ~TIMER_LINE;
	test_check("next interrupt after reload", test_wait_for_flag(&IH_ITR(IH1), TIMER_LINE, 10));
	test_check("counter reloaded", TIMER_READ_TIM(TIMER) <= SHORT_LOAD);
	timer_stop();
}

int main(void) {
	test_start("MPU timer test");
	test_reset_values();
	test_start_loads();
	test_rate();
	test_stop_keeps_value();
	test_one_shot();
	test_autoreload();
	return test_finish();
}

#include "stopwatch.h"

#include <omap.h>

#define STOPWATCH_TICKS_PER_US	(STOPWATCH_TICKS_PER_MS / 1000)

void stopwatch_init(void) {
	TIMER_CNTL_TIMER(TIMER1) = 0;
	TIMER_LOAD_TIM(TIMER1) = 0xFFFFFFFF;
	TIMER_CNTL_TIMER(TIMER1) = TIMER_CNTL_TIMER_ST_START | TIMER_CNTL_TIMER_AR_AUTORELOAD | TIMER_CNTL_TIMER_PTV_DIV2 |
		TIMER_CNTL_TIMER_CLOCK_ENABLE;
}

stopwatch_t stopwatch_get(void) {
	return ~TIMER_READ_TIM(TIMER1);
}

uint32_t stopwatch_elapsed_us(stopwatch_t start) {
	return (stopwatch_get() - start) / STOPWATCH_TICKS_PER_US;
}

uint32_t stopwatch_elapsed_ms(stopwatch_t start) {
	return (stopwatch_get() - start) / STOPWATCH_TICKS_PER_MS;
}

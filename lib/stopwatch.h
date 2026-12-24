#pragma once

#include <omap.h>

/* MPU TIMER1 counts down from 0xFFFFFFFF at CLKIN / 2 and wraps after about 715 s. */
#define STOPWATCH_TICKS_PER_MS	(CLKIN_FREQ / 2 / 1000)

typedef uint32_t stopwatch_t;

void stopwatch_init(void);
stopwatch_t stopwatch_get(void);
uint32_t stopwatch_elapsed_us(stopwatch_t start);
uint32_t stopwatch_elapsed_ms(stopwatch_t start);

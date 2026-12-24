#pragma once

#include <omap.h>

/* CK_GEN1 after clock_init(): CLKIN * 26 / 2. */
#define CLOCK_CK_GEN1_FREQ	156000000

void clock_init(void);

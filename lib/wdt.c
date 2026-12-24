#include "wdt.h"

#include <omap.h>

/* SPRU682A section 2.2: 0xF5 then 0xA0 switches the MPU watchdog to a general-purpose timer. */
#define WDT_DISABLE_FIRST	0xF5
#define WDT_DISABLE_SECOND	0xA0

void wdt_disable(void) {
	WDT_TIMER_MODE = WDT_DISABLE_FIRST;
	WDT_TIMER_MODE = WDT_DISABLE_SECOND;
}

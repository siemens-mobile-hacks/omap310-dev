#pragma once

#include <omap.h>

/* UART1, the U-Boot and Linux console (ttyS0) of the SX1. */
#define CONSOLE_UART		UART1
#define CONSOLE_BAUD_RATE	115200

void console_init(void);
void console_write(const void *data, uint32_t size);

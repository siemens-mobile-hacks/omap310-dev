#pragma once

#include <omap.h>

/* UART1, the U-Boot and Linux console (ttyS0) of the SX1. */
#define CONSOLE_UART		UART1
#define CONSOLE_BAUD_RATE	115200

typedef void console_output_t(const void *data, uint32_t size);

void console_init(void);
/* Sends the console to @output instead of the UART, for example to USB; NULL returns it to the UART. */
void console_set_output(console_output_t *output);
void console_write(const void *data, uint32_t size);

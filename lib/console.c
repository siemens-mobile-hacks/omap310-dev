#include "console.h"

#include <omap.h>

#include "uart.h"

#define Y14_UART1_TX	1

static console_output_t *console_output;

void console_init(void) {
	CONFIG_FUNC_MUX_CTRL_9 = (CONFIG_FUNC_MUX_CTRL_9 & ~CONFIG_FUNC_MUX_CTRL_9_CONF_TX1_R) |
		(Y14_UART1_TX << CONFIG_FUNC_MUX_CTRL_9_CONF_TX1_R_SHIFT);
	uart_init(CONSOLE_UART, CONSOLE_BAUD_RATE);
}

void console_set_output(console_output_t *output) {
	console_output = output;
}

void console_write(const void *data, uint32_t size) {
	if (console_output) {
		console_output(data, size);
	} else {
		uart_write(CONSOLE_UART, data, size);
	}
}

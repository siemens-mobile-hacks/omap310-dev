#include "console.h"

#include "uart.h"

static console_output_t *console_output;

void console_init(void) {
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

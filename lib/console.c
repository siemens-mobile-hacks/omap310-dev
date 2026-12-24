#include "console.h"

#include "uart.h"

void console_init(void) {
	uart_init(CONSOLE_UART, CONSOLE_BAUD_RATE);
}

void console_write(const void *data, uint32_t size) {
	uart_write(CONSOLE_UART, data, size);
}

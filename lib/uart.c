#include "uart.h"

#include <omap.h>

/*
 * SPRU676 section 5.8: baud rate = UART clock / (16 * divisor), here from the 12-MHz CLKIN.
 * OSC_12M_SEL divides by 6.5 more, for example 115200 baud with a divisor of 1.
 */
#define UART_DIVIDER_X2			32
#define UART_DIVIDER_12M_SEL_X2	208

static uint32_t uart_get_divisor(uint32_t divider_x2, uint32_t baud_rate) {
	uint32_t divisor = (CLKIN_FREQ * 2 + (divider_x2 * baud_rate) / 2) / (divider_x2 * baud_rate);
	return MAX(divisor, 1);
}

static uint32_t uart_get_error(uint32_t divider_x2, uint32_t divisor, uint32_t baud_rate) {
	int error = (int) ((CLKIN_FREQ * 2) / (divider_x2 * divisor)) - (int) baud_rate;
	return error < 0 ? -error : error;
}

void uart_init(uint32_t uart, uint32_t baud_rate) {
	uint32_t divisor = uart_get_divisor(UART_DIVIDER_X2, baud_rate);
	uint32_t divisor_12m = uart_get_divisor(UART_DIVIDER_12M_SEL_X2, baud_rate);
	bool is_osc_12m = uart_get_error(UART_DIVIDER_12M_SEL_X2, divisor_12m, baud_rate) <
		uart_get_error(UART_DIVIDER_X2, divisor, baud_rate);
	if (is_osc_12m)
		divisor = divisor_12m;

	UART_MDR1(uart) = UART_MDR1_MODE_SELECT_DISABLE;
	UART_OSC_12M_SEL(uart) = is_osc_12m ? UART_OSC_12M_SEL_OSC_12M_SEL : 0;
	UART_LCR(uart) = UART_LCR_DIV_EN;
	UART_DLL(uart) = divisor & 0xFF;
	UART_DLH(uart) = divisor >> 8;
	UART_LCR(uart) = UART_LCR_CHAR_LENGTH_BITS_8;
	UART_FCR(uart) = UART_FCR_FIFO_EN | UART_FCR_RX_FIFO_CLEAR | UART_FCR_TX_FIFO_CLEAR;
	UART_MCR(uart) = UART_MCR_DTR | UART_MCR_RTS;
	UART_MDR1(uart) = UART_MDR1_MODE_SELECT_UART;
}

void uart_putc(uint32_t uart, char character) {
	while (UART_SSR(uart) & UART_SSR_TX_FIFO_FULL);
	UART_THR(uart) = character;
}

void uart_write(uint32_t uart, const void *data, uint32_t size) {
	const char *bytes = data;
	for (uint32_t i = 0; i < size; i++)
		uart_putc(uart, bytes[i]);
}

bool uart_has_rx_data(uint32_t uart) {
	return (UART_LSR(uart) & UART_LSR_RX_FIFO_E) != 0;
}

uint8_t uart_getc(uint32_t uart) {
	while (!uart_has_rx_data(uart));
	return UART_RHR(uart);
}

void uart_flush(uint32_t uart) {
	while (!(UART_LSR(uart) & UART_LSR_TX_SR_E));
}

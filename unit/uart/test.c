#include <omap.h>
#include <stopwatch.h>
#include <uart.h>

#include "test.h"

/* UART1 is the console; UART2 is untouched by the BSL. */
#define UART					UART2
#define BAUD_RATE				115200
#define FRAME_BITS				10
#define LOOPBACK_BYTES			16
#define TRANSFER_TIME_US		(LOOPBACK_BYTES * FRAME_BITS * 1000000 / BAUD_RATE)
#define TIMEOUT_MS				100

static void test_reset_values(void) {
	test_category("Reset values");
	/* SPRS197D Tables 3-68 and 3-69 */
	test_eq_u32("LCR", 0x00, UART_LCR(UART));
	test_eq_u32("IER", 0x00, UART_IER(UART));
	test_eq_u32("IIR", UART_IIR_IT_PENDING_NONE, UART_IIR(UART));
	test_eq_u32("LSR", UART_LSR_TX_FIFO_E | UART_LSR_TX_SR_E, UART_LSR(UART));
	test_eq_u32("MDR1", UART_MDR1_MODE_SELECT_DISABLE, UART_MDR1(UART));
}

static bool loopback_receive(uint8_t *data, uint32_t size) {
	stopwatch_t start = stopwatch_get();

	for (uint32_t i = 0; i < size; i++) {
		while (!uart_has_rx_data(UART)) {
			if (stopwatch_elapsed_ms(start) >= TIMEOUT_MS)
				return false;
		}
		data[i] = UART_RHR(UART);
	}
	return true;
}

static void test_loopback(void) {
	test_category("Loopback at 115200 baud");
	uart_init(UART, BAUD_RATE);
	UART_MCR(UART) |= UART_MCR_LOOPBACK_EN;

	uint8_t sent[LOOPBACK_BYTES];
	uint8_t received[LOOPBACK_BYTES] = { 0 };
	for (uint32_t i = 0; i < LOOPBACK_BYTES; i++)
		sent[i] = 0xA5 ^ (i * 37);

	stopwatch_t start = stopwatch_get();
	for (uint32_t i = 0; i < LOOPBACK_BYTES; i++)
		UART_THR(UART) = sent[i];
	test_check("transmitter busy after THR writes", !(UART_LSR(UART) & UART_LSR_TX_SR_E));
	bool is_received = loopback_receive(received, LOOPBACK_BYTES);
	uint32_t elapsed_us = stopwatch_elapsed_us(start);

	test_check("all bytes received", is_received);
	bool is_equal = true;
	for (uint32_t i = 0; i < LOOPBACK_BYTES; i++)
		is_equal = is_equal && sent[i] == received[i];
	test_check("bytes match", is_equal);
	test_check("transfer takes the frame time", elapsed_us >= TRANSFER_TIME_US * 9 / 10);
	test_check("transmitter empty", UART_LSR(UART) & UART_LSR_TX_SR_E);
}

static void test_interrupts(void) {
	test_category("Interrupt identification");
	UART_IER(UART) = UART_IER_THR_IT;
	test_eq_u32("THR interrupt with an empty TX FIFO", UART_IIR_IT_TYPE_THR,
		UART_IIR(UART) & (UART_IIR_IT_TYPE | UART_IIR_IT_PENDING));

	UART_IER(UART) = UART_IER_RHR_IT;
	UART_THR(UART) = 0x5A;
	stopwatch_t start = stopwatch_get();
	while (!uart_has_rx_data(UART) && stopwatch_elapsed_ms(start) < TIMEOUT_MS);
	start = stopwatch_get();
	while ((UART_IIR(UART) & UART_IIR_IT_PENDING) && stopwatch_elapsed_ms(start) < TIMEOUT_MS);
	test_eq_u32("RX time-out for a byte below the trigger level", UART_IIR_IT_TYPE_RX_TIMEOUT,
		UART_IIR(UART) & (UART_IIR_IT_TYPE | UART_IIR_IT_PENDING));
	uart_getc(UART);
	test_eq_u32("no interrupt after reading RHR", UART_IIR_IT_PENDING_NONE, UART_IIR(UART) & UART_IIR_IT_PENDING);
	UART_IER(UART) = 0;
}

int main(void) {
	test_start("UART test");
	test_reset_values();
	test_loopback();
	test_interrupts();
	return test_finish();
}

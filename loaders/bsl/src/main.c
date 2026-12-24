#include <stddef.h>
#include <string.h>

#include <omap.h>

#include <clock.h>
#include <console.h>
#include <crc32.h>
#include <emif.h>
#include <stopwatch.h>
#include <uart.h>
#include <wdt.h>

#include "protocol.h"

#define MAX_PAYLOAD_SIZE		0x1000
#define RECEIVE_TIMEOUT_MS		200

typedef void (*payload_entry_t)(void);

static uint8_t payload_buffer[MAX_PAYLOAD_SIZE];

static bool receive_bytes(void *data, uint32_t size) {
	uint8_t *bytes = data;
	stopwatch_t idle_start = stopwatch_get();

	for (uint32_t offset = 0; offset < size; offset++) {
		while (!uart_has_rx_data(CONSOLE_UART)) {
			if (stopwatch_elapsed_ms(idle_start) >= RECEIVE_TIMEOUT_MS)
				return false;
		}
		bytes[offset] = uart_getc(CONSOLE_UART);
		idle_start = stopwatch_get();
	}
	return true;
}

static bool receive_request(preloader_request_t *request, void *payload) {
	uint8_t sync;
	if (!receive_bytes(&sync, sizeof(sync)))
		return false;
	if (sync != PRELOADER_SYNC)
		return false;
	if (!receive_bytes(request, sizeof(*request)))
		return false;
	if (request->payload_size > MAX_PAYLOAD_SIZE)
		return false;
	if (!receive_bytes(payload, request->payload_size))
		return false;
	return request->crc == crc32(request, offsetof(preloader_request_t, crc));
}

static void send_info(void) {
	preloader_info_t info = {
		.version = PRELOADER_PROTOCOL_VERSION,
		.max_payload_size = MAX_PAYLOAD_SIZE,
	};
	info.crc = crc32(&info, offsetof(preloader_info_t, crc));
	console_write(&info, sizeof(info));
}

static void send_status(enum preloader_status status) {
	uart_putc(CONSOLE_UART, status);
	uart_flush(CONSOLE_UART);
}

static bool is_memory_valid(const preloader_request_t *request) {
	return request->memory_crc == crc32((const void *) request->address, request->memory_size);
}

static void cmd_write(const preloader_request_t *request, const void *payload) {
	if (request->encoding != PRELOADER_ENCODING_RAW) {
		send_status(PRELOADER_NAK);
		return;
	}

	memcpy((void *) request->address, payload, request->payload_size);
	send_status(is_memory_valid(request) ? PRELOADER_OK : PRELOADER_NAK);
}

static void cmd_go(const preloader_request_t *request) {
	if (!is_memory_valid(request)) {
		send_status(PRELOADER_NAK);
		return;
	}

	send_status(PRELOADER_OK);
	((payload_entry_t) request->argument)();
	while (true);
}

int main(void) {
	wdt_disable();
	clock_init();
	emif_init();
	stopwatch_init();
	console_init();
	send_info();

	while (true) {
		preloader_request_t request;
		if (!receive_request(&request, payload_buffer))
			continue;

		switch (request.command) {
			case PRELOADER_HELLO:
				send_info();
				break;
			case PRELOADER_WRITE:
				cmd_write(&request, payload_buffer);
				break;
			case PRELOADER_GO:
				cmd_go(&request);
				break;
			default:
				send_status(PRELOADER_NAK);
				break;
		}
	}
}

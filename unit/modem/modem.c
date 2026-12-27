#include <omap.h>
#include <string.h>
#include <uart.h>

#include "modem.h"

char reply[REPLY_MAX];
uint32_t reply_size;

/* 3GPP TS 27.010 section 5.2.1.6: the FCS is the ones complement of the reversed CRC-8 with polynomial x^8+x^2+x+1. */
static uint8_t cmux_fcs(const uint8_t *data, uint32_t size) {
	uint8_t crc = 0xFF;

	for (uint32_t i = 0; i < size; i++) {
		crc ^= data[i];
		for (int bit = 0; bit < 8; bit++)
			crc = (crc & 1) ? (crc >> 1) ^ 0xE0 : crc >> 1;
	}
	return 0xFF - crc;
}

void cmux_send(uint8_t dlci, uint8_t control, const void *info, uint32_t size) {
	uint8_t header[3] = { (dlci << 2) | CMUX_CR | CMUX_EA, control, (size << 1) | CMUX_EA };

	uart_putc(UART, CMUX_FLAG);
	uart_write(UART, header, sizeof(header));
	uart_write(UART, info, size);
	uart_putc(UART, cmux_fcs(header, sizeof(header)));
	uart_putc(UART, CMUX_FLAG);
}

static bool receive_byte(stopwatch_t start, uint8_t *byte) {
	while (!uart_has_rx_data(UART)) {
		if (stopwatch_elapsed_ms(start) >= REPLY_TIMEOUT_MS)
			return false;
	}
	*byte = UART_RHR(UART);
	return true;
}

/* Receives one frame; returns false on a timeout. */
bool cmux_receive(uint8_t *dlci, uint8_t *control, uint8_t *info, uint32_t *size) {
	stopwatch_t start = stopwatch_get();
	uint8_t header[3];
	uint8_t byte = 0;
	uint8_t fcs;

	while (byte != CMUX_FLAG) {
		if (!receive_byte(start, &byte))
			return false;
	}
	do {
		if (!receive_byte(start, &header[0]))
			return false;
	} while (header[0] == CMUX_FLAG);
	for (uint32_t i = 1; i < sizeof(header); i++) {
		if (!receive_byte(start, &header[i]))
			return false;
	}
	*dlci = header[0] >> 2;
	*control = header[1] & ~CMUX_PF;
	*size = header[2] >> 1;
	for (uint32_t i = 0; i < *size; i++) {
		if (!receive_byte(start, &info[i]))
			return false;
	}
	return receive_byte(start, &fcs) && fcs == cmux_fcs(header, sizeof(header));
}

bool cmux_open(uint8_t dlci) {
	uint8_t info[CMUX_INFO_MAX];
	uint8_t frame_dlci, control;
	uint32_t size;

	cmux_send(dlci, CMUX_SABM | CMUX_PF, NULL, 0);
	while (cmux_receive(&frame_dlci, &control, info, &size)) {
		if (frame_dlci == dlci && control == CMUX_UA)
			return true;
	}
	return false;
}

/* Sends one IPC message on dlci and receives the next frame on it; reply holds CMUX_INFO_MAX octets. */
bool ipc_request(uint8_t dlci, const uint8_t *request, uint32_t request_size, uint8_t *reply, uint32_t *size) {
	uint8_t frame_dlci, control;

	cmux_send(dlci, CMUX_UIH, request, request_size);
	while (cmux_receive(&frame_dlci, &control, reply, size)) {
		if (frame_dlci == dlci && control == CMUX_UIH)
			return true;
	}
	return false;
}

/* Sends one IPC message and returns the length of its reply, which may span several frames, or 0 on a timeout. */
uint32_t ipc_get_reply_length(uint8_t dlci, const uint8_t *request, uint32_t request_size) {
	uint8_t info[CMUX_INFO_MAX];
	uint8_t frame_dlci, control;
	uint32_t size;

	if (!ipc_request(dlci, request, request_size, info, &size) || size < IPC_HEADER_SIZE)
		return 0;

	uint32_t length = IPC_HEADER_SIZE + (info[4] | (info[5] << 8));
	uint32_t received = size;
	while (received < length && cmux_receive(&frame_dlci, &control, info, &size)) {
		if (frame_dlci == dlci && control == CMUX_UIH)
			received += size;
	}
	return received == length ? length : 0;
}

bool ipc_has_reply(
	uint8_t dlci,
	const uint8_t *request,
	uint32_t request_size,
	const uint8_t *expected,
	uint32_t expected_size
) {
	uint8_t reply[CMUX_INFO_MAX];
	uint32_t size;

	return ipc_request(dlci, request, request_size, reply, &size) && size == expected_size &&
		!memcmp(reply, expected, size);
}

static bool is_indication(
	uint8_t dlci,
	uint8_t control,
	const uint8_t *info,
	uint32_t size,
	const uint8_t *expected,
	uint32_t expected_size
) {
	return dlci == INDICATION_DLCI && control == CMUX_UIH && size == expected_size && !memcmp(info, expected, size);
}

bool wait_for_indication(const uint8_t *expected, uint32_t expected_size) {
	uint8_t info[CMUX_INFO_MAX];
	uint8_t dlci, control;
	uint32_t size;

	while (cmux_receive(&dlci, &control, info, &size)) {
		if (is_indication(dlci, control, info, size, expected, expected_size))
			return true;
	}
	return false;
}

static bool is_final_result(void) {
	static const char *const finals[] = { "\r\nOK\r\n", "\r\nERROR\r\n", "\r\nCONNECT\r\n", "\r\nNO CARRIER\r\n" };

	for (uint32_t i = 0; i < sizeof(finals) / sizeof(finals[0]); i++) {
		uint32_t length = strlen(finals[i]);
		if (reply_size >= length && !memcmp(&reply[reply_size - length], finals[i], length))
			return true;
	}
	char *error = strstr(reply, "ERROR: ");
	return error && strstr(error, "\r\n");
}

/* Collects the AT channel until the final result code, or the prompt when prompt is set. */
bool receive_reply(bool is_prompt) {
	uint8_t info[CMUX_INFO_MAX];
	uint8_t dlci, control;
	uint32_t size;

	while (cmux_receive(&dlci, &control, info, &size)) {
		if (dlci != AT_DLCI || control != CMUX_UIH)
			continue;
		if (reply_size + size >= REPLY_MAX)
			return false;
		memcpy(&reply[reply_size], info, size);
		reply_size += size;
		reply[reply_size] = '\0';
		if (is_prompt ? strstr(reply, "> ") != NULL : is_final_result())
			return true;
	}
	return false;
}

/* Writes prefix and the decimal number to command. */
void format_command(char *command, const char *prefix, uint32_t number) {
	char digits[10];
	uint32_t count = 0;

	do {
		digits[count++] = '0' + number % 10;
		number /= 10;
	} while (number);
	strcpy(command, prefix);
	command += strlen(prefix);
	while (count)
		*command++ = digits[--count];
	*command = '\0';
}

void at_send(const char *text) {
	reply_size = 0;
	reply[0] = '\0';
	cmux_send(AT_DLCI, CMUX_UIH, text, strlen(text));
}

const char *at(const char *command) {
	at_send(command);
	cmux_send(AT_DLCI, CMUX_UIH, "\r", 1);
	if (!receive_reply(false))
		return "";
	return reply;
}

bool reply_has(const char *command, const char *expected) {
	return strstr(at(command), expected) != NULL;
}

/* Sends an AT command and waits for both its final result and the expected indication on DLCI 5. */
bool at_has_indication(const char *command, const uint8_t *expected, uint32_t expected_size) {
	uint8_t info[CMUX_INFO_MAX];
	uint8_t dlci, control;
	uint32_t size;
	bool has_result = false;
	bool has_indication = false;

	at_send(command);
	cmux_send(AT_DLCI, CMUX_UIH, "\r", 1);
	while (!(has_result && has_indication) && cmux_receive(&dlci, &control, info, &size)) {
		if (is_indication(dlci, control, info, size, expected, expected_size)) {
			has_indication = true;
		} else if (dlci == AT_DLCI && control == CMUX_UIH && reply_size + size < REPLY_MAX) {
			memcpy(&reply[reply_size], info, size);
			reply_size += size;
			reply[reply_size] = '\0';
			has_result = is_final_result();
		}
	}
	return has_indication && strstr(reply, "\r\nOK\r\n");
}

bool wait_for_sim(void) {
	stopwatch_t start = stopwatch_get();

	while (stopwatch_elapsed_ms(start) < SIM_READY_TIMEOUT_MS) {
		if (!reply_has("AT+CPIN?", "SIM busy") && !reply_has("AT+CPIN?", "+CME ERROR: 14"))
			return true;
	}
	return false;
}

bool wait_for_urc(const char *urc) {
	stopwatch_t start = stopwatch_get();

	while (stopwatch_elapsed_ms(start) < ACCESSORY_TIMEOUT_MS) {
		if (reply_has("AT", urc))
			return true;
	}
	return false;
}

void uart_select_pads(void) {
	uint32_t mux = CONFIG_FUNC_MUX_CTRL_C & ~(CONFIG_FUNC_MUX_CTRL_C_CONF_TX2_R | CONFIG_FUNC_MUX_CTRL_C_CONF_RTS2_R);

	CONFIG_FUNC_MUX_CTRL_C = mux | (V6_UART2_TX << CONFIG_FUNC_MUX_CTRL_C_CONF_TX2_R_SHIFT) |
		(W5_UART2_RTS << CONFIG_FUNC_MUX_CTRL_C_CONF_RTS2_R_SHIFT);
}

/* Repeats the command until its reply holds the expected text, for at most timeout_ms. */
bool wait_for_reply(const char *command, const char *expected, uint32_t timeout_ms) {
	stopwatch_t start = stopwatch_get();

	while (stopwatch_elapsed_ms(start) < timeout_ms) {
		if (reply_has(command, expected))
			return true;
	}
	return false;
}

/* Collects the AT channel until the final result of a command that waits for the network, for at most timeout_ms. */
bool receive_final_reply(uint32_t timeout_ms) {
	stopwatch_t start = stopwatch_get();

	while (stopwatch_elapsed_ms(start) < timeout_ms) {
		if (receive_reply(false))
			return true;
	}
	return false;
}

const char *at_wait(const char *command, uint32_t timeout_ms) {
	at_send(command);
	cmux_send(AT_DLCI, CMUX_UIH, "\r", 1);
	return receive_final_reply(timeout_ms) ? reply : "";
}

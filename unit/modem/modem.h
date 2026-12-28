#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <stopwatch.h>

/*
 * Service manual L2.5e section 5.5: the E-GOLD+ modem talks to UART2 through a 3GPP TS 27.010 multiplexer. The SIM
 * of tests.toml has the IMSI 001010123456789, PIN 1234 and PUK 12345678.
 */
#define UART					UART2
#define BAUD_RATE				115200
#define AT_DLCI					1
/* linux-on-sx1 doc/sx1.ipc.ods, sheet Сервер: the DSY sends its requests on DLCI 4, SoundDevice.mda talks on DLCI 6. */
#define IPC_DLCI				4
#define INDICATION_DLCI			5
#define SOUND_DLCI				6
/* linux-on-sx1 include/arch/sx1/ipc_dsy.h: [destination, group, command, status, length low, length high]. */
#define IPC_HEADER_SIZE			6
#define REPLY_TIMEOUT_MS		3000
#define SIM_READY_TIMEOUT_MS	3000
#define ACCESSORY_TIMEOUT_MS	3000
#define REPLY_MAX				1024
/* SPRS197D Table 2-3: the V6 and W5 pads drive UART2.TX and UART2.RTS in mode 1; after reset they drive low. */
#define V6_UART2_TX				1
#define W5_UART2_RTS			1

/* 3GPP TS 27.010 sections 5.2.1 to 5.2.6: basic option frames. */
#define CMUX_FLAG				0xF9
#define CMUX_EA					0x01
#define CMUX_CR					0x02
#define CMUX_PF					0x10
#define CMUX_INFO_MAX			127
/* 3GPP TS 27.010 section 5.7.2: the default N1 of the basic option. */
#define CMUX_N1					31

enum cmux_frame_type {
	CMUX_SABM = 0x2F,
	CMUX_UA = 0x63,
	CMUX_DISC = 0x43,
	CMUX_UIH = 0xEF,
};

/* 3GPP TS 27.010 sections 5.4.6.3.3 and 5.4.6.3.7: control channel messages and the RTC bit of the V.24 signals. */
enum cmux_control_type {
	CMUX_CLD = 0xC0,
	CMUX_MSC = 0xE0,
};

#define CMUX_MSC_RTC			0x04

/* 3GPP TS 27.005 section 3.5.1: CTRL-Z ends the PDU after the prompt. */
#define CTRL_Z					0x1A

extern char reply[REPLY_MAX];
extern uint32_t reply_size;

void cmux_send(uint8_t dlci, uint8_t control, const void *info, uint32_t size);
bool cmux_receive(uint8_t *dlci, uint8_t *control, uint8_t *info, uint32_t *size);
bool cmux_open(uint8_t dlci);
bool ipc_request(uint8_t dlci, const uint8_t *request, uint32_t request_size, uint8_t *reply, uint32_t *size);
uint32_t ipc_get_reply_length(uint8_t dlci, const uint8_t *request, uint32_t request_size);
bool ipc_has_reply(
	uint8_t dlci,
	const uint8_t *request,
	uint32_t request_size,
	const uint8_t *expected,
	uint32_t expected_size
);
bool wait_for_indication(const uint8_t *expected, uint32_t expected_size);
bool receive_reply(bool is_prompt);
void format_command(char *command, const char *prefix, uint32_t number);
void at_send(const char *text);
const char *at(const char *command);
bool reply_has(const char *command, const char *expected);
bool at_has_indication(const char *command, const uint8_t *expected, uint32_t expected_size);
bool wait_for_sim(void);
bool wait_for_urc(const char *urc);
void uart_select_pads(void);
bool wait_for_reply(const char *command, const char *expected, uint32_t timeout_ms);
bool receive_final_reply(uint32_t timeout_ms);
const char *at_wait(const char *command, uint32_t timeout_ms);

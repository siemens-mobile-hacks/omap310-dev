#include <omap.h>
#include <stdio.h>
#include <string.h>
#include <uart.h>

#include "test.h"
#include "modem.h"

/*
 * A call between two emulators in the GSM network of the emulator's bts stack, which numbers the IMSI 001010123456789
 * as 123456789 and 001010000001001 as 1001. Both run this test at the same time with --audio-capture and --audio-input:
 * the first SIM calls the second one. The tone that one microphone hears reaches the speaker of the other phone, and
 * each runner checks its own speaker.
 */
#define NETWORK_TIMEOUT_MS		30000
#define CALL_TIMEOUT_MS			30000
#define PEER_TIMEOUT_MS			60000
#define CALLER_IMSI				"001010123456789"
#define CALLER_NUMBER			"123456789"
#define CALLEE_NUMBER			"1001"

/* Not a whole number of periods in a speech frame of 20 ms, so that a repeated or lost frame breaks the phase. */
#define TONE_HZ					1010
#define TONE_MS					3000
/* GSM 06.10 full rate speech repeats a tone with 1 to 2 % of error; a lost frame gives over 50 %. */
#define CODEC_LOSS_PERCENT		5
/* The network loses single speech frames in the first three seconds of a call. */
#define PHASE_SETTLE_MS			5000
#define PHASE_MS				10000
#define DTMF_MS					1500

static void sleep_ms(uint32_t duration_ms) {
	stopwatch_t start = stopwatch_get();

	while (stopwatch_elapsed_ms(start) < duration_ms);
}

static void speak(void) {
	sleep_ms(PHASE_SETTLE_MS);
	printf("# HOST-CMD: AUDIO_PLAY hz=%u ms=%u db=0\n", TONE_HZ, TONE_MS);
	sleep_ms(PHASE_MS - PHASE_SETTLE_MS);
}

static void listen(void) {
	sleep_ms(PHASE_MS);
	printf("# HOST-CMD: AUDIO_TONE hz=%u rate=48000 ms=%u codec_loss_percent=%u\n", TONE_HZ, TONE_MS,
		CODEC_LOSS_PERCENT);
}

/*
 * 3GPP TS 27.007 section 7.18: <stat> 3 alerting, 0 active; section 7.8: +COLP. BenQ AT Command Set Master R75,
 * AT+CIND: call status 12<x>, call x rings at the other party, and 14<x>, it is established.
 */
static void test_caller(void) {
	test_category("Outgoing call");
	test_check("connected number reported", reply_has("AT+COLP=1", "\r\nOK\r\n"));
	test_check("indicators reported", reply_has("AT+CMER=3,0,0,1,0", "\r\nOK\r\n"));
	test_check("dialed", reply_has("ATD" CALLEE_NUMBER ";", "\r\nOK\r\n"));
	test_check("alerting reported", wait_for_reply("AT", "+CIEV: 8,121", CALL_TIMEOUT_MS));
	test_check("alerting", wait_for_reply("AT+CLCC", "+CLCC: 1,0,3,0,0,\"" CALLEE_NUMBER "\"", CALL_TIMEOUT_MS));
	test_check("answered", wait_for_reply("AT", "+COLP: \"" CALLEE_NUMBER "\"", CALL_TIMEOUT_MS));
	test_check("answer reported",
		strstr(reply, "+CIEV: 8,141") || wait_for_reply("AT", "+CIEV: 8,141", CALL_TIMEOUT_MS));
	test_check("active", reply_has("AT+CLCC", "+CLCC: 1,0,0,0,0,\"" CALLEE_NUMBER "\""));
	speak();
	listen();
	test_check("tone sent", reply_has("AT+VTS=5", "\r\nOK\r\n"));
	sleep_ms(DTMF_MS);
	test_check("hung up", strstr(at_wait("ATH", CALL_TIMEOUT_MS), "\r\nOK\r\n") != NULL);
	test_check("cause 16", reply_has("AT+CEER", "+CEER: 16\r\n"));

	test_category("Incoming call refused");
	test_check("ringing", wait_for_reply("AT", "\r\nRING\r\n", PEER_TIMEOUT_MS));
	test_check("refused", strstr(at_wait("AT+CHUP", CALL_TIMEOUT_MS), "\r\nOK\r\n") != NULL);
}

/*
 * 3GPP TS 27.007 sections 6.11, 7.6 and 8.1: +CRING, +CLIP and <pas> 3, ringing. The modem firmware v15 (a01676) adds
 * the line of the call to +CRING.
 */
static void test_callee(void) {
	test_category("Incoming call");
	test_check("bearer and number reported", reply_has("AT+CRC=1;+CLIP=1", "\r\nOK\r\n"));
	test_check("ringing", wait_for_reply("AT", "\r\n+CRING: VOICE,1\r\n", PEER_TIMEOUT_MS));
	test_check("listed", reply_has("AT+CLCC", "+CLCC: 1,1,4,0,0,\"" CALLER_NUMBER "\""));
	test_check("phone ringing", reply_has("AT+CPAS", "+CPAS: 3\r\n"));
	test_check("number of the caller", wait_for_reply("AT", "+CLIP: \"" CALLER_NUMBER "\"", CALL_TIMEOUT_MS));
	test_check("answered", strstr(at_wait("ATA", CALL_TIMEOUT_MS), "\r\nOK\r\n") != NULL);
	test_check("active", reply_has("AT+CLCC", "+CLCC: 1,1,0,0,0,\"" CALLER_NUMBER "\""));
	listen();
	speak();
	at_send("");
	test_check("NO CARRIER", receive_final_reply(CALL_TIMEOUT_MS) && strstr(reply, "\r\nNO CARRIER\r\n"));

	test_category("Outgoing call refused");
	test_check("dialed", reply_has("ATD" CALLER_NUMBER ";", "\r\nOK\r\n"));
	test_check("BUSY", wait_for_reply("AT", "\r\nBUSY\r\n", CALL_TIMEOUT_MS));
}

int main(void) {
	test_start("GSM modem call between two phones");
	uart_select_pads();
	uart_init(UART, BAUD_RATE);
	test_check("DLCI 0 opens", cmux_open(0));
	test_check("DLCI 1 opens", cmux_open(AT_DLCI));
	test_check("ATE0", reply_has("ATE0", "\r\nOK\r\n"));
	test_check("verbose errors", reply_has("AT+CMEE=2", "\r\nOK\r\n"));
	test_check("SIM answers", wait_for_sim());
	test_check("registered", wait_for_reply("AT+CREG?", "+CREG: 0,1", NETWORK_TIMEOUT_MS));
	if (reply_has("AT+CIMI", CALLER_IMSI)) {
		sleep_ms(NETWORK_TIMEOUT_MS / 2);
		test_caller();
	} else {
		test_callee();
	}
	return test_finish();
}

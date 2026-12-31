#include <omap.h>
#include <string.h>
#include <uart.h>

#include "test.h"
#include "modem.h"

/*
 * The GSM network of the emulator's bts stack numbers the SIM of tests.toml, IMSI 001010123456789, as 123456789 and
 * has no subscriber 5550199. A call to the own number comes back as a second call, which the busy mobile refuses.
 */
#define NETWORK_TIMEOUT_MS		30000
#define CALL_TIMEOUT_MS			30000
#define OWN_NUMBER				"123456789"
#define UNKNOWN_NUMBER			"5550199"

static bool has_no_call(void) {
	return reply_has("AT+CLCC", "\r\nOK\r\n") && strstr(reply, "+CLCC:") == NULL;
}

/*
 * 3GPP TS 27.007 section 7.18: call 1, mobile originated, dialing, voice, no conference. R75 AT+CIND: indicator 5 is
 * "call" and 8 "call status", 111 for call 1 dialing and 101 for call 1 released.
 */
static void test_dialing(void) {
	test_category("Outgoing call hung up while dialing");
	test_check("no call", has_no_call());
	test_check("no call status yet", reply_has("AT+CIND?", "+CIND: 4,4,1,0,0,0,0,0,"));
	test_check("indicators reported", reply_has("AT+CMER=3,0,0,1", "\r\nOK\r\n"));
	test_check("dialed", reply_has("ATD" OWN_NUMBER ";", "\r\nOK\r\n"));
	test_check("dialing reported", wait_for_reply("AT", "+CIEV: 8,111\r\n", CALL_TIMEOUT_MS));
	test_check("call in progress", strstr(reply, "+CIEV: 5,1\r\n") != NULL);
	test_check("listed", reply_has("AT+CLCC", "+CLCC: 1,0,2,0,0,\"" OWN_NUMBER "\",129\r\n"));
	test_check("phone busy with a call", reply_has("AT+CPAS", "+CPAS: 4\r\n"));
	test_check("second call refused", reply_has("ATD" UNKNOWN_NUMBER ";", "+CME ERROR: operation not allowed"));
	test_check("no tones before the answer", reply_has("AT+VTS=1", "+CME ERROR: operation not allowed"));
	test_check("no key before the answer", reply_has("AT^SDPC=1,1", "+CME ERROR: operation not supported"));
	test_check("no key held", reply_has("AT^SDPC?", "\r\nOK\r\n") && strstr(reply, "^SDPC:") == NULL);
	test_check("hung up", strstr(at_wait("ATH", CALL_TIMEOUT_MS), "\r\nOK\r\n") != NULL);
	test_check("release reported", wait_for_reply("AT", "+CIEV: 8,101\r\n", CALL_TIMEOUT_MS));
	test_check("no call in progress", strstr(reply, "+CIEV: 5,0\r\n") != NULL);
	test_check("last call status", reply_has("AT+CIND?", "+CIND: 4,4,1,0,0,0,0,101,"));
	test_check("not listed", has_no_call());
}

/* 3GPP TS 24.008 section 10.5.4.11: cause 17, user busy. R75 AT+CIND: 1 takes an indicator out of AT+CMER=3,0,0,1. */
static void test_busy(void) {
	test_category("Call to a busy subscriber");
	test_check("call indicator hidden", reply_has("AT+CIND=,,,,1", "\r\nOK\r\n"));
	test_check("dialed", reply_has("ATD" OWN_NUMBER ";", "\r\nOK\r\n"));
	test_check("only the call status reported",
		wait_for_reply("AT", "+CIEV: 8,111\r\n", CALL_TIMEOUT_MS) && strstr(reply, "+CIEV: 5") == NULL);
	test_check("BUSY", wait_for_reply("AT", "\r\nBUSY\r\n", CALL_TIMEOUT_MS));
	test_check("cause 17", reply_has("AT+CEER", "+CEER: 17\r\n"));
	test_check("not listed", has_no_call());
}

/* osmo-msc releases a call to a number that it does not know with cause 18, no user responding. */
static void test_unknown_number(void) {
	test_category("Call to an unknown number");
	test_check("dialed", reply_has("ATD" UNKNOWN_NUMBER ";", "\r\nOK\r\n"));
	test_check("NO ANSWER", wait_for_reply("AT", "\r\nNO ANSWER\r\n", CALL_TIMEOUT_MS));
	test_check("cause 18", reply_has("AT+CEER", "+CEER: 18\r\n"));
}

/* 3GPP TS 24.008 section 4.5.3: the released RR connection leaves the mobile registered and reachable. */
static void test_after_calls(void) {
	test_category("After the calls");
	test_check("no call to answer", reply_has("ATA", "\r\nNO CARRIER\r\n"));
	test_check("still registered", reply_has("AT+CREG?", "+CREG: 0,1"));
	test_check("network answers", reply_has("AT+CUSD=1,\"*#100#\",15", "\r\nOK\r\n") &&
		wait_for_reply("AT", "+CUSD: 0,\"Your extension is " OWN_NUMBER "\",15", NETWORK_TIMEOUT_MS));
}

int main(void) {
	test_start("GSM modem call test");
	uart_select_pads();
	uart_init(UART, BAUD_RATE);
	test_check("DLCI 0 opens", cmux_open(0));
	test_check("DLCI 1 opens", cmux_open(AT_DLCI));
	test_check("ATE0", reply_has("ATE0", "\r\nOK\r\n"));
	test_check("verbose errors", reply_has("AT+CMEE=2", "\r\nOK\r\n"));
	test_check("SIM answers", wait_for_sim());
	test_check("registered", wait_for_reply("AT+CREG?", "+CREG: 0,1", NETWORK_TIMEOUT_MS));
	test_dialing();
	test_busy();
	test_unknown_number();
	test_after_calls();
	return test_finish();
}

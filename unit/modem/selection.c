#include <omap.h>
#include <stopwatch.h>
#include <string.h>
#include <uart.h>

#include "test.h"
#include "modem.h"

/*
 * tests.toml gives the emulator its built-in cell, PLMN 00101 (the home network of the SIM), and a cell of PLMN
 * 00102 that rejects every location update with cause 11 (3GPP TS 24.008 4.4.4.7, PLMN not allowed).
 */
#define SELECTION_TIMEOUT_MS	30000

/* 3GPP TS 27.007 section 7.3: the list shows the serving PLMN as current and the other one as available. */
static void test_list(void) {
	test_category("PLMN list");
	test_check("registered at home", wait_for_reply("AT+CREG?", "+CREG: 0,1", SELECTION_TIMEOUT_MS));
	const char *list = at_wait("AT+COPS=?", SELECTION_TIMEOUT_MS);
	test_check("home current", strstr(list, "(2,\"00101\",\"00101\",\"00101\")") != NULL);
	test_check("other available", strstr(list, "(1,\"00102\",\"00102\",\"00102\")") != NULL);
}

/*
 * 3GPP TS 23.122 4.4.3.1.2 and 3GPP TS 24.008 4.4.4.7: a PLMN selected by hand that rejects the SIM with cause 11
 * goes to EF FPLMN (GSM 11.11 section 10.3.16) and leaves the mobile without service.
 */
static void test_manual_rejected(void) {
	test_category("Manual selection");
	test_check("selected", strstr(at_wait("AT+COPS=1,2,\"00102\"", SELECTION_TIMEOUT_MS), "\r\nOK\r\n") != NULL);
	test_check("denied", wait_for_reply("AT+CREG?", "+CREG: 0,3", SELECTION_TIMEOUT_MS));
	test_check("manual mode", reply_has("AT+COPS?", "+COPS: 1"));
	test_check("forbidden on the SIM",
		wait_for_reply("AT+CRSM=176,28539,0,0,12", "\"FFFFFFFFFFFFFFFFFF00F120\"", SELECTION_TIMEOUT_MS));
	test_check("listed as forbidden", strstr(at_wait("AT+COPS=?", SELECTION_TIMEOUT_MS), "(3,\"00102\"") != NULL);
	test_check("UCS2 character set", reply_has("AT+CSCS=\"UCS2\"", "\r\nOK\r\n"));
	test_check("name in UCS2",
		strstr(at_wait("AT+COPS=?", SELECTION_TIMEOUT_MS), "(3,\"00300030003100300032\"") != NULL);
	test_check("GSM character set", reply_has("AT+CSCS=\"GSM\"", "\r\nOK\r\n"));
	test_check("PLMN not allowed in EF LOCI",
		reply_has("AT+CRSM=176,28542,0,0,11", "\"FFFFFFFFFFFFFFFFFF0002\""));
	test_check("missing PLMN",
		strstr(at_wait("AT+COPS=1,2,\"00199\"", SELECTION_TIMEOUT_MS), "+CME ERROR: 30") != NULL);
}

/* 3GPP TS 23.122 4.4.3.1.1: automatic selection skips the forbidden PLMN and registers at home again. */
static void test_automatic(void) {
	test_category("Automatic selection");
	test_check("selected", reply_has("AT+COPS=0", "\r\nOK\r\n"));
	test_check("registered at home", wait_for_reply("AT+CREG?", "+CREG: 0,1", SELECTION_TIMEOUT_MS));
	test_check("home operator", reply_has("AT+COPS=3,2;+COPS?", "+COPS: 0,2,\"00101\""));
}

/*
 * 3GPP TS 27.007 section 7.3: a selection by hand while the radio comes back after +COPS=2 waits for the search the
 * start makes.
 */
static void test_selection_at_start(void) {
	test_category("Selection while the radio starts");
	test_check("deregistered", reply_has("AT+COPS=2", "\r\nOK\r\n"));
	test_check("selected", strstr(at_wait("AT+COPS=1,2,\"00101\"", SELECTION_TIMEOUT_MS), "\r\nOK\r\n") != NULL);
	test_check("registered at home", wait_for_reply("AT+CREG?", "+CREG: 0,1", SELECTION_TIMEOUT_MS));
	test_check("automatic again", reply_has("AT+COPS=0", "\r\nOK\r\n"));
}

int main(void) {
	test_start("GSM modem PLMN selection test");
	uart_select_pads();
	uart_init(UART, BAUD_RATE);
	test_check("DLCI 0 opens", cmux_open(0));
	test_check("DLCI 1 opens", cmux_open(AT_DLCI));
	test_check("ATE0", reply_has("ATE0", "\r\nOK\r\n"));
	test_check("numeric errors", reply_has("AT+CMEE=1", "\r\nOK\r\n"));
	test_check("SIM answers", wait_for_sim());
	test_list();
	test_manual_rejected();
	test_automatic();
	test_selection_at_start();
	return test_finish();
}

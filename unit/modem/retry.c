#include <omap.h>
#include <string.h>
#include <uart.h>

#include "test.h"
#include "modem.h"

/*
 * The built-in cell of tests.toml answers the first 8 requests for a dedicated channel with Immediate Assignment
 * Reject and a T3122 of 1 s, and rejects every GPRS attach with GMM cause 17, network failure, an abnormal case of
 * 3GPP TS 24.008 4.7.3.1.5: the mobile attaches again after T3311 (15 s).
 */
#define NETWORK_TIMEOUT_MS		30000
#define T3311_MARGIN_MS			25000

/*
 * 3GPP TS 24.008 4.4.4.9 b and 3GPP TS 44.018 3.3.1.1.3.2: a location update whose access is rejected waits for T3122
 * and is not counted as an attempt; counted, the fourth one would stop the updates (the cell has no T3212).
 */
static void test_access_reject(void) {
	test_category("Location update after access rejects");
	test_check("registered", wait_for_reply("AT+CREG?", "+CREG: 0,1", NETWORK_TIMEOUT_MS));
}

/* 3GPP TS 24.008 4.7.3.1.5 and 3GPP TS 27.007 section 10.1.20: a rejected attach fails, then retries on T3311. */
static void test_attach_retry(void) {
	test_category("Attach retried on T3311");
	test_check("GPRS registration reported", reply_has("AT+CGREG=1", "\r\nOK\r\n"));
	test_check("attach fails", strstr(at_wait("AT+CGATT=1", NETWORK_TIMEOUT_MS), "+CME ERROR") != NULL);
	test_check("not attached", reply_has("AT+CGREG?", "+CGREG: 1,0"));
	test_check("attach tried again", wait_for_reply("AT", "+CGREG: 2", T3311_MARGIN_MS));
	test_check("detach", reply_has("AT+CGATT=0", "\r\nOK\r\n"));
	test_check("not searching", wait_for_reply("AT+CGREG?", "+CGREG: 1,0", NETWORK_TIMEOUT_MS));
	test_check("no more attempts", !wait_for_reply("AT", "+CGREG: 2", T3311_MARGIN_MS));
}

int main(void) {
	test_start("GSM modem retry test");
	uart_select_pads();
	uart_init(UART, BAUD_RATE);
	test_check("DLCI 0 opens", cmux_open(0));
	test_check("DLCI 1 opens", cmux_open(AT_DLCI));
	test_check("ATE0", reply_has("ATE0", "\r\nOK\r\n"));
	test_check("numeric errors", reply_has("AT+CMEE=1", "\r\nOK\r\n"));
	test_check("SIM answers", wait_for_sim());
	test_access_reject();
	test_attach_retry();
	return test_finish();
}

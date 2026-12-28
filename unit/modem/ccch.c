#include <omap.h>
#include <string.h>
#include <uart.h>

#include "test.h"
#include "modem.h"

/*
 * The built-in cell of tests.toml has two CCCH timeslots, TS0 and TS2, and SDCCH/8 on TS1. The IMSI of the SIM ends
 * in 789: with 16 paging blocks per CCCH (8 a multiframe, BS_PA_MFRMS 2), 789 mod 32 = 21 puts it in CCCH_GROUP 1,
 * so the mobile listens for paging, accesses and gets its assignments on TS2 (3GPP TS 45.002 6.5.1 iii and 6.5.2).
 */
#define NETWORK_TIMEOUT_MS		30000

/* 3GPP TS 44.018 3.3.1.1: the location update goes through RACH and AGCH on TS2 and SDCCH/8 on TS1. */
static void test_registration(void) {
	test_category("Registration on a cell with two CCCHs");
	test_check("registered", wait_for_reply("AT+CREG?", "+CREG: 0,1", NETWORK_TIMEOUT_MS));
}

/* 3GPP TS 44.018 3.5.2.1 and 3.5.3.1: packet access and the downlink assignment of the Attach Accept use TS2. */
static void test_attach(void) {
	test_category("GPRS attach on a cell with two CCCHs");
	test_check("attach", strstr(at_wait("AT+CGATT=1", NETWORK_TIMEOUT_MS), "\r\nOK\r\n") != NULL);
	test_check("attached", reply_has("AT+CGREG?", "+CGREG: 0,1"));
}

int main(void) {
	test_start("GSM modem CCCH timeslot test");
	uart_select_pads();
	uart_init(UART, BAUD_RATE);
	test_check("DLCI 0 opens", cmux_open(0));
	test_check("DLCI 1 opens", cmux_open(AT_DLCI));
	test_check("ATE0", reply_has("ATE0", "\r\nOK\r\n"));
	test_check("numeric errors", reply_has("AT+CMEE=1", "\r\nOK\r\n"));
	test_check("SIM answers", wait_for_sim());
	test_registration();
	test_attach();
	return test_finish();
}

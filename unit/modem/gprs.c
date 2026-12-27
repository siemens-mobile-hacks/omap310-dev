#include <omap.h>
#include <stopwatch.h>
#include <string.h>
#include <uart.h>

#include "test.h"
#include "modem.h"

/* The network authenticates the attach, ciphers with GEA and gives the context an address from its pool. */
#define GPRS_TIMEOUT_MS		60000
#define ADDRESS_PREFIX		"+CGPADDR: 1,\""

/* The +CGPADDR reply carries a dotted IPv4 address other than 0.0.0.0. */
static bool has_network_address(const char *reply) {
	const char *address = strstr(reply, ADDRESS_PREFIX);
	uint32_t dots = 0;
	bool has_nonzero_digit = false;

	if (!address)
		return false;
	for (address += strlen(ADDRESS_PREFIX); *address != '"'; address++) {
		if (*address == '.') {
			dots++;
		} else if (*address >= '1' && *address <= '9') {
			has_nonzero_digit = true;
		} else if (*address != '0') {
			return false;
		}
	}
	return dots == 3 && has_nonzero_digit;
}

/* 3GPP TS 27.007 sections 10.1.9, 10.1.10, 10.1.14 and 10.1.20: attach, activation and the address of the context. */
static void test_attach_and_activate(void) {
	test_category("GPRS");
	test_check("registered", wait_for_reply("AT+CREG?", "+CREG: 0,1", GPRS_TIMEOUT_MS));
	test_check("context defined", reply_has("AT+CGDCONT=1,\"IP\",\"internet\"", "\r\nOK\r\n"));
	test_check("attached", strstr(at_wait("AT+CGATT=1", GPRS_TIMEOUT_MS), "\r\nOK\r\n") != NULL);
	test_check("attach state", reply_has("AT+CGATT?", "+CGATT: 1"));
	test_check("GPRS registration", reply_has("AT+CGREG?", "+CGREG: 0,1"));
	test_check("activated", strstr(at_wait("AT+CGACT=1,1", GPRS_TIMEOUT_MS), "\r\nOK\r\n") != NULL);
	test_check("context active", reply_has("AT+CGACT?", "+CGACT: 1,1"));
	test_check("address", has_network_address(at("AT+CGPADDR=1")));
	test_check("deactivated", reply_has("AT+CGACT=0,1", "\r\nOK\r\n") && reply_has("AT+CGACT?", "+CGACT: 1,0"));
	test_check("detached", reply_has("AT+CGATT=0", "\r\nOK\r\n") && reply_has("AT+CGATT?", "+CGATT: 0"));
}

int main(void) {
	test_start("GSM modem GPRS test");
	uart_select_pads();
	uart_init(UART, BAUD_RATE);
	test_check("DLCI 0 opens", cmux_open(0));
	test_check("DLCI 1 opens", cmux_open(AT_DLCI));
	test_check("ATE0", reply_has("ATE0", "\r\nOK\r\n"));
	test_check("numeric errors", reply_has("AT+CMEE=1", "\r\nOK\r\n"));
	test_check("SIM answers", wait_for_sim());
	test_attach_and_activate();
	return test_finish();
}

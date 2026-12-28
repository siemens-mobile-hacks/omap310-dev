#include <omap.h>
#include <stopwatch.h>
#include <string.h>
#include <uart.h>

#include "test.h"
#include "modem.h"

/* The network authenticates the attach, ciphers with GEA and gives the context an address from its pool. */
#define GPRS_TIMEOUT_MS		60000
#define ADDRESS_PREFIX		"+CGPADDR: 1,\""
#define SECOND_AT_DLCI		2
#define ACTIVATE_COMMAND	"AT+CGACT=1,1\r"
#define CHANNEL_REPLY_MAX	128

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
	test_check("GPRS location", reply_has("AT+CGREG=2", "\r\nOK\r\n") && reply_has("AT+CGREG?", "+CGREG: 2,1,\""));
	test_check("activated", strstr(at_wait("AT+CGACT=1,1", GPRS_TIMEOUT_MS), "\r\nOK\r\n") != NULL);
	test_check("context active", reply_has("AT+CGACT?", "+CGACT: 1,1"));
	test_check("address", has_network_address(at("AT+CGPADDR=1")));
	test_check("deactivated", reply_has("AT+CGACT=0,1", "\r\nOK\r\n") && reply_has("AT+CGACT?", "+CGACT: 1,0"));
}

/* Collects both AT channels until each holds OK, for at most timeout_ms. */
static bool receive_ok_on_both(uint32_t timeout_ms) {
	static const uint8_t dlcis[] = { AT_DLCI, SECOND_AT_DLCI };
	char texts[2][CHANNEL_REPLY_MAX] = { "", "" };
	uint32_t sizes[2] = { 0, 0 };
	stopwatch_t start = stopwatch_get();
	uint8_t info[CMUX_INFO_MAX];
	uint8_t dlci, control;
	uint32_t size;

	while (stopwatch_elapsed_ms(start) < timeout_ms) {
		if (strstr(texts[0], "\r\nOK\r\n") && strstr(texts[1], "\r\nOK\r\n"))
			return true;
		if (!cmux_receive(&dlci, &control, info, &size) || control != CMUX_UIH)
			continue;
		for (uint32_t i = 0; i < 2; i++) {
			if (dlci != dlcis[i] || sizes[i] + size >= CHANNEL_REPLY_MAX)
				continue;
			memcpy(&texts[i][sizes[i]], info, size);
			sizes[i] += size;
			texts[i][sizes[i]] = '\0';
		}
	}
	return false;
}

/* 3GPP TS 27.007 section 10.1.10: an activation asked for on two channels at once completes on both. */
static void test_concurrent_activation(void) {
	test_category("Activation from two channels");
	test_check("second channel opens", cmux_open(SECOND_AT_DLCI));
	cmux_send(AT_DLCI, CMUX_UIH, ACTIVATE_COMMAND, strlen(ACTIVATE_COMMAND));
	cmux_send(SECOND_AT_DLCI, CMUX_UIH, ACTIVATE_COMMAND, strlen(ACTIVATE_COMMAND));
	test_check("both activate", receive_ok_on_both(GPRS_TIMEOUT_MS));
	test_check("context active", reply_has("AT+CGACT?", "+CGACT: 1,1"));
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
	test_concurrent_activation();
	return test_finish();
}

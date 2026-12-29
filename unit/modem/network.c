#include <omap.h>
#include <stopwatch.h>
#include <string.h>
#include <uart.h>

#include "test.h"
#include "modem.h"

/*
 * The GSM network of the emulator's bts stack: it numbers the SIM of tests.toml, IMSI 001010123456789, as
 * 123456789, its SMS centre is +1234, and it names itself "PMB887X emulator" and "PMB887X" in MM Information.
 * Registration takes authentication and ciphering.
 */
#define NETWORK_TIMEOUT_MS		30000

/*
 * 3GPP TS 27.005 section 4.3 and 3GPP TS 23.040 section 9.2.2.2: SMSC +1234, then an SMS-SUBMIT to 123456789 with
 * a relative validity period and the GSM 7-bit text "Hello".
 */
#define SELF_PDU				"039121431100098121436587F90000AA05C8329BFD06"
#define SELF_TPDU_LENGTH		18
#define HELLO_USER_DATA			"05C8329BFD06"
/* 3GPP TS 27.005 section 3.4.1: a message stored in the SIM. */
#define CMTI_PREFIX				"+CMTI: \"SM\","
/* 3GPP TS 24.011 sections 5.3.2.1 and 6.3.1: the CP-ACK and the RP-ACK of a received message, with a margin. */
#define SMS_ACKNOWLEDGE_MS		5000

/* 3GPP TS 27.007 sections 7.2 and 7.3: registered in the home network, with its location area. */
static void test_registration(void) {
	test_category("Registration");
	test_check("registered", wait_for_reply("AT+CREG?", "+CREG: 0,1", NETWORK_TIMEOUT_MS));
	test_check("location", reply_has("AT+CREG=2", "\r\nOK\r\n") && reply_has("AT+CREG?", "+CREG: 2,1,\"0001\",\""));
	test_check("operator", reply_has("AT+COPS=3,2", "\r\nOK\r\n") && reply_has("AT+COPS?", "+COPS: 0,2,\"00101\""));
}

/*
 * 3GPP TS 24.008 sections 4.3.4 and 4.4.3: radio off detaches the IMSI, radio on attaches it again in the stored
 * location area; the network names itself in MM Information after an IMSI attach.
 */
static void test_attach(void) {
	test_category("IMSI detach and attach");
	test_check("radio off", reply_has("AT+CFUN=0", "\r\nOK\r\n"));
	test_check("detached", wait_for_reply("AT+CREG?", "+CREG: 2,0", NETWORK_TIMEOUT_MS));
	test_check("radio on", reply_has("AT+CFUN=1", "\r\nOK\r\n"));
	test_check("attached", wait_for_reply("AT+CREG?", "+CREG: 2,1,", NETWORK_TIMEOUT_MS));
	test_check("network name",
		wait_for_reply("AT+COPS=3,0;+COPS?", "+COPS: 0,0,\"PMB887X emulator\"", NETWORK_TIMEOUT_MS));
	test_check("short network name", reply_has("AT+COPS=3,1;+COPS?", "+COPS: 0,1,\"PMB887X\""));
}

/* The index after the storage name of a +CMTI indication in the last reply, 0 without one. */
static uint32_t get_indication_index(void) {
	const char *indication = strstr(reply, CMTI_PREFIX);
	const char *digit = indication ? indication + strlen(CMTI_PREFIX) : "";
	uint32_t index = 0;

	for (; *digit >= '0' && *digit <= '9'; digit++)
		index = index * 10 + (*digit - '0');
	return index;
}

/* Reads and deletes the announced message; true when it is the "Hello" sent to the own number. */
static bool read_delivered(uint32_t index) {
	char command[16];

	format_command(command, "AT+CMGR=", index);
	bool is_hello = reply_has(command, "+CMGR: 0,,") && strstr(reply, HELLO_USER_DATA) != NULL;
	format_command(command, "AT+CMGD=", index);
	at(command);
	return is_hello;
}

/*
 * 3GPP TS 27.005 sections 3.4.1, 3.5.1 and 4.3: a message to the own number goes out through the SMS centre and
 * comes back stored, announced by +CMTI. Messages the network still had queued for the SIM may come first.
 */
static void test_sms_to_self(void) {
	char command[16];
	bool is_delivered = false;

	test_category("SMS through the network");
	test_check("PDU mode", reply_has("AT+CMGF=0", "\r\nOK\r\n"));
	test_check("store and indicate", reply_has("AT+CNMI=2,1", "\r\nOK\r\n"));
	format_command(command, "AT+CMGS=", SELF_TPDU_LENGTH);
	at_send(command);
	cmux_send(AT_DLCI, CMUX_UIH, "\r", 1);
	test_check("prompt", receive_reply(true));
	at_send(SELF_PDU);
	cmux_send(AT_DLCI, CMUX_UIH, (const char[]) { CTRL_Z }, 1);
	test_check("sent", receive_final_reply(NETWORK_TIMEOUT_MS) && strstr(reply, "+CMGS: ") != NULL);

	stopwatch_t start = stopwatch_get();
	while (!is_delivered && stopwatch_elapsed_ms(start) < NETWORK_TIMEOUT_MS) {
		uint32_t index = get_indication_index();
		if (index) {
			is_delivered = read_delivered(index);
		} else {
			at("AT");
		}
	}
	test_check("delivered", is_delivered);
}

/*
 * 3GPP TS 27.005 sections 3.1, 3.3.3, 3.4.1 and 3.5.1: in text mode with +CSDH=1 a routed message shows the header
 * fields, ending with the service centre of international type and the length, then the text.
 */
static void test_routed_text(void) {
	test_category("+CMT in text mode");
	test_check("text mode", reply_has("AT+CMGF=1", "\r\nOK\r\n"));
	test_check("header fields", reply_has("AT+CSDH=1", "\r\nOK\r\n"));
	test_check("routed", reply_has("AT+CNMI=2,2", "\r\nOK\r\n"));
	at_send("AT+CMGS=\"123456789\"");
	cmux_send(AT_DLCI, CMUX_UIH, "\r", 1);
	test_check("prompt", receive_reply(true));
	at_send("Hello");
	cmux_send(AT_DLCI, CMUX_UIH, (const char[]) { CTRL_Z }, 1);
	test_check("sent", receive_final_reply(NETWORK_TIMEOUT_MS) && strstr(reply, "+CMGS: ") != NULL);
	test_check("delivered with the header", wait_for_reply("AT", "+CMT: \"123456789\",,\"", NETWORK_TIMEOUT_MS) &&
		strstr(reply, ",145,5\r\nHello") != NULL);
}

/*
 * 3GPP TS 27.007 section 7.3 and 3GPP TS 24.008 section 4.3.4: +COPS=2 answers once the IMSI detach has ended. The
 * detach releases every MM connection, so the last short message is acknowledged first: the network keeps no
 * transaction with this mobile for the next test with the same IMSI.
 */
static void test_deregistration(void) {
	test_category("Deregistration");
	stopwatch_t start = stopwatch_get();
	while (stopwatch_elapsed_ms(start) < SMS_ACKNOWLEDGE_MS);
	test_check("deregistered", strstr(at_wait("AT+COPS=2", NETWORK_TIMEOUT_MS), "\r\nOK\r\n") != NULL);
}

int main(void) {
	test_start("GSM modem network test");
	uart_select_pads();
	uart_init(UART, BAUD_RATE);
	test_check("DLCI 0 opens", cmux_open(0));
	test_check("DLCI 1 opens", cmux_open(AT_DLCI));
	test_check("ATE0", reply_has("ATE0", "\r\nOK\r\n"));
	test_check("SIM answers", wait_for_sim());
	test_registration();
	test_attach();
	test_sms_to_self();
	test_routed_text();
	test_deregistration();
	return test_finish();
}

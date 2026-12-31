#include <omap.h>
#include <string.h>
#include <uart.h>

#include "test.h"
#include "modem.h"

/*
 * The HLR of the emulator's bts stack answers *#100# with the MSISDN, *#101# with the IMSI and keeps a *#102#
 * dialogue open (osmo-hlr own-msisdn, own-imsi and test-idle); it numbers the SIM of tests.toml, IMSI
 * 001010123456789, as 123456789. *#200# and *#201# go to the stack's EUSE (bts/services/euse.py): a menu, and a
 * dialogue the network starts. All answers use the GSM 7 bit default alphabet, data coding scheme 15.
 */
#define NETWORK_TIMEOUT_MS		30000
/* The start of the answer of osmo-hlr test-idle, which keeps the dialogue open. */
#define IDLE_ANSWER				"+CUSD: 0,\"Keeping your session idle"
/*
 * 3GPP TS 27.005 section 4.3 and 3GPP TS 23.040 section 9.2.2.2: SMSC +1234, then an SMS-SUBMIT to 123456789 with
 * a relative validity period and the GSM 7-bit text "Hello".
 */
#define SELF_SUBMIT_COMMAND		"AT+CMGS=18"
#define SELF_PDU				"039121431100098121436587F90000AA05C8329BFD06"
/* "*#101#" and the start of "Your IMSI is " in the UCS2 TE character set (3GPP TS 27.007 section 5.5). */
#define OWN_IMSI_UCS2			"002A00230031003000310023"
#define YOUR_IMSI_UCS2			"0059006F0075007200200049004D005300490020006900730020"
/* "*#100#" in UCS2, and "Your extension is 123456789" packed in the GSM 7 bit default alphabet (23.038 6.1.2.1.1). */
#define OWN_MSISDN_UCS2			"002A00230031003000300023"
#define YOUR_EXTENSION_PACKED	"D9775D0E2AE3E965F73CFD7683D273504C36A3D56C375C0E"
/* 3GPP TS 29.002 17.7.4 and 3GPP TS 23.038 6.1.2.3.1: 160 octets of USSD-String hold 182 packed septets. */
#define USSD_SEPTETS_MAX		182
#define CUSD_PREFIX				"AT+CUSD=1,\""

/* 3GPP TS 24.090 section 6.1 and 3GPP TS 27.007 section 7.15: the answer of the network ends the dialogue. */
static void test_request(void) {
	test_category("Mobile initiated USSD");
	test_check("registered", wait_for_reply("AT+CREG?", "+CREG: 0,1", NETWORK_TIMEOUT_MS));
	test_check("MSISDN asked", reply_has("AT+CUSD=1,\"*#100#\",15", "\r\nOK\r\n"));
	test_check("MSISDN answered",
		wait_for_reply("AT", "+CUSD: 0,\"Your extension is 123456789\",15", NETWORK_TIMEOUT_MS));
	test_check("IMSI asked without a data coding scheme", reply_has("AT+CUSD=1,\"*#101#\"", "\r\nOK\r\n"));
	test_check("IMSI answered", wait_for_reply("AT", "+CUSD: 0,\"Your IMSI is 001010123456789\",15",
		NETWORK_TIMEOUT_MS));
}

/* 3GPP TS 27.007 sections 5.5 and 7.15: with +CSCS="UCS2" the string goes both ways as UCS2 hexadecimal. */
static void test_ucs2(void) {
	test_category("USSD in UCS2");
	test_check("UCS2 character set", reply_has("AT+CSCS=\"UCS2\"", "\r\nOK\r\n"));
	test_check("IMSI asked", reply_has("AT+CUSD=1,\"" OWN_IMSI_UCS2 "\",15", "\r\nOK\r\n"));
	test_check("IMSI answered", wait_for_reply("AT", "+CUSD: 0,\"" YOUR_IMSI_UCS2, NETWORK_TIMEOUT_MS));
	test_check("GSM character set", reply_has("AT+CSCS=\"GSM\"", "\r\nOK\r\n"));
}

/*
 * 3GPP TS 24.090 sections 5.1.1 and 6.1: one USSD transaction at a time; the mobile may clear an open dialogue,
 * after which a new one starts.
 */
static void test_cancel(void) {
	test_category("Open dialogue cancelled");
	test_check("dialogue opened", reply_has("AT+CUSD=1,\"*#102#\",15", "\r\nOK\r\n"));
	test_check("network keeps it open", wait_for_reply("AT", IDLE_ANSWER, NETWORK_TIMEOUT_MS));
	test_check("second dialogue refused", reply_has("AT+CUSD=1,\"*#100#\",15", "+CME ERROR: operation not allowed"));
	test_check("cancelled", reply_has("AT+CUSD=2", "\r\nOK\r\n"));
	test_check("new dialogue", reply_has("AT+CUSD=1,\"*#100#\",15", "\r\nOK\r\n"));
	test_check("new dialogue answered",
		wait_for_reply("AT", "+CUSD: 0,\"Your extension is 123456789\",15", NETWORK_TIMEOUT_MS));
}

/* 3GPP TS 24.090 section 6.1: the network asks for more within the dialogue the mobile started. */
static void test_menu(void) {
	test_category("Menu");
	test_check("menu asked", reply_has("AT+CUSD=1,\"*#200#\",15", "\r\nOK\r\n"));
	test_check("network asks", wait_for_reply("AT", "+CUSD: 1,\"Pick 1 or 2\",15", NETWORK_TIMEOUT_MS));
	test_check("answered", reply_has("AT+CUSD=1,\"2\",15", "\r\nOK\r\n"));
	test_check("result", wait_for_reply("AT", "+CUSD: 0,\"You picked 2\",15", NETWORK_TIMEOUT_MS));
}

/*
 * 3GPP TS 24.090 section 5.1.1: the network starts a dialogue with a request, which the mobile may clear. The answer
 * to a request goes the same way as in the menu.
 */
static void test_network_dialogue(void) {
	test_category("Network initiated USSD");
	test_check("dialogue asked for", reply_has("AT+CUSD=1,\"*#201#\",15", "\r\nOK\r\n"));
	test_check("first dialogue ends",
		wait_for_reply("AT", "+CUSD: 0,\"Network dialogue follows\",15", NETWORK_TIMEOUT_MS));
	test_check("request", wait_for_reply("AT", "+CUSD: 1,\"Reply please\",15", NETWORK_TIMEOUT_MS));
	test_check("cancelled", reply_has("AT+CUSD=2", "\r\nOK\r\n"));
	test_check("new dialogue", reply_has("AT+CUSD=1,\"*#100#\",15", "\r\nOK\r\n"));
	test_check("new dialogue answered",
		wait_for_reply("AT", "+CUSD: 0,\"Your extension is 123456789\",15", NETWORK_TIMEOUT_MS));
}

/*
 * 3GPP TS 24.008 sections 4.5.1.1 and 4.5.1.3: a short message gets its own MM connection beside the one of a USSD
 * dialogue, and comes back to the mobile while the dialogue stays open.
 */
static void test_sms_during_dialogue(void) {
	test_category("SMS during a USSD dialogue");
	test_check("dialogue opened", reply_has("AT+CUSD=1,\"*#102#\",15", "\r\nOK\r\n"));
	test_check("network keeps it open", wait_for_reply("AT", IDLE_ANSWER, NETWORK_TIMEOUT_MS));
	test_check("PDU mode", reply_has("AT+CMGF=0", "\r\nOK\r\n"));
	test_check("store and indicate", reply_has("AT+CNMI=2,1", "\r\nOK\r\n"));
	at_send(SELF_SUBMIT_COMMAND);
	cmux_send(AT_DLCI, CMUX_UIH, "\r", 1);
	test_check("prompt", receive_reply(true));
	at_send(SELF_PDU);
	cmux_send(AT_DLCI, CMUX_UIH, (const char[]) { CTRL_Z }, 1);
	test_check("sent", receive_final_reply(NETWORK_TIMEOUT_MS) && strstr(reply, "+CMGS: ") != NULL);
	test_check("delivered", wait_for_reply("AT", "+CMTI: \"SM\",", NETWORK_TIMEOUT_MS));
	test_check("cancelled", reply_has("AT+CUSD=2", "\r\nOK\r\n"));
}

/*
 * The channel profiles AT&F2 and AT&F3 of the SX1 modem select UCS2 and AT&F1 does not (SX1 E-GOLD firmware v15,
 * 9ff07c). The Symbian telephony server relies on UCS2 and on the USSD-String in hexadecimal octets; R75 documents
 * only AT&F0. ITU-T V.250 section 6.1.2: a value the DCE does not recognize gives ERROR.
 */
static void test_sx1_profile(void) {
	test_category("SX1 channel profile");
	test_check("unknown profile refused",
		reply_has("AT&F256", "\r\nERROR\r\n") && reply_has("AT+CSCS?", "+CSCS: \"GSM\""));
	test_check("profile 1", reply_has("AT&F1", "\r\nOK\r\n") && reply_has("AT+CSCS?", "+CSCS: \"GSM\""));
	test_check("profile 1 without the caller number", reply_has("AT+CLIP?", "+CLIP: 0,"));
	test_check("profile 2", reply_has("AT&F2", "\r\nOK\r\n") && reply_has("AT+CLIP?", "+CLIP: 1,"));
	test_check("MSISDN asked in UCS2", reply_has("AT+CUSD=1,\"" OWN_MSISDN_UCS2 "\"", "\r\nOK\r\n"));
	test_check("answer in octets",
		wait_for_reply("AT", "+CUSD: 0,\"" YOUR_EXTENSION_PACKED "\",15", NETWORK_TIMEOUT_MS));
	test_check("factory profile", reply_has("AT&F", "\r\nOK\r\n") && reply_has("AT+CSCS?", "+CSCS: \"GSM\""));
}

/* Sends AT+CUSD=1,"AAA..." with count characters in frames of N1 octets and collects the final result. */
static bool long_request_has(uint32_t count, const char *expected) {
	char command[sizeof(CUSD_PREFIX) + USSD_SEPTETS_MAX + 1];
	uint32_t length = sizeof(CUSD_PREFIX) - 1;

	memcpy(command, CUSD_PREFIX, length);
	memset(&command[length], 'A', count);
	length += count;
	command[length++] = '"';
	reply_size = 0;
	reply[0] = '\0';
	for (uint32_t offset = 0; offset < length; offset += CMUX_N1) {
		uint32_t chunk = length - offset < CMUX_N1 ? length - offset : CMUX_N1;
		cmux_send(AT_DLCI, CMUX_UIH, &command[offset], chunk);
	}
	cmux_send(AT_DLCI, CMUX_UIH, "\r", 1);
	return receive_reply(false) && strstr(reply, expected) != NULL;
}

/*
 * 3GPP TS 29.002 17.7.4 and 3GPP TS 27.007 section 9.2.1: a string that does not pack into 160 octets is refused
 * before it reaches the network; the longest one that fits goes out and its dialogue ends (osmo-hlr cannot parse the
 * long BER length and the network releases it).
 */
static void test_long_string(void) {
	test_category("Longest USSD string");
	test_check("too long refused", long_request_has(USSD_SEPTETS_MAX + 1, "+CME ERROR: text string too long"));
	test_check("longest sent", long_request_has(USSD_SEPTETS_MAX, "\r\nOK\r\n"));
	test_check("dialogue ends", wait_for_reply("AT", "+CUSD: ", NETWORK_TIMEOUT_MS));
}

/*
 * 3GPP TS 27.007 section 7.3 and 3GPP TS 24.008 section 4.3.4: +COPS=2 answers once the IMSI detach has ended, so the
 * network has released this mobile and keeps no transaction with it for the next test with the same IMSI.
 */
static void test_deregistration(void) {
	test_category("Deregistration");
	test_check("deregistered", strstr(at_wait("AT+COPS=2", NETWORK_TIMEOUT_MS), "\r\nOK\r\n") != NULL);
}

int main(void) {
	test_start("GSM modem USSD test");
	uart_select_pads();
	uart_init(UART, BAUD_RATE);
	test_check("DLCI 0 opens", cmux_open(0));
	test_check("DLCI 1 opens", cmux_open(AT_DLCI));
	test_check("ATE0", reply_has("ATE0", "\r\nOK\r\n"));
	test_check("verbose errors", reply_has("AT+CMEE=2", "\r\nOK\r\n"));
	test_check("SIM answers", wait_for_sim());
	test_request();
	test_ucs2();
	test_cancel();
	test_menu();
	test_network_dialogue();
	test_sms_during_dialogue();
	test_long_string();
	test_sx1_profile();
	test_deregistration();
	return test_finish();
}

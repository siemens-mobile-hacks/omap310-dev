#include <omap.h>
#include <stopwatch.h>
#include <string.h>
#include <uart.h>

#include "test.h"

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

enum cmux_frame_type {
	CMUX_SABM = 0x2F,
	CMUX_UA = 0x63,
	CMUX_UIH = 0xEF,
};

/* 3GPP TS 27.005 section 3.5.1: CTRL-Z ends the PDU after the prompt. */
#define CTRL_Z					0x1A

/*
 * 3GPP TS 23.040 section 9.2.2.2: an SMS-SUBMIT to +49123456789 with a relative validity period and the GSM 7-bit text
 * "Hello"; the leading 00 says the SMSC address is not given (3GPP TS 27.005 section 4.4).
 */
#define SUBMIT_PDU				"0011000B919421436587F90000AA05C8329BFD06"
#define SUBMIT_TPDU_LENGTH		19

static char reply[REPLY_MAX];
static uint32_t reply_size;

/* 3GPP TS 27.010 section 5.2.1.6: the FCS is the ones complement of the reversed CRC-8 with polynomial x^8+x^2+x+1. */
static uint8_t cmux_fcs(const uint8_t *data, uint32_t size) {
	uint8_t crc = 0xFF;

	for (uint32_t i = 0; i < size; i++) {
		crc ^= data[i];
		for (int bit = 0; bit < 8; bit++)
			crc = (crc & 1) ? (crc >> 1) ^ 0xE0 : crc >> 1;
	}
	return 0xFF - crc;
}

static void cmux_send(uint8_t dlci, uint8_t control, const void *info, uint32_t size) {
	uint8_t header[3] = { (dlci << 2) | CMUX_CR | CMUX_EA, control, (size << 1) | CMUX_EA };

	uart_putc(UART, CMUX_FLAG);
	uart_write(UART, header, sizeof(header));
	uart_write(UART, info, size);
	uart_putc(UART, cmux_fcs(header, sizeof(header)));
	uart_putc(UART, CMUX_FLAG);
}

static bool receive_byte(stopwatch_t start, uint8_t *byte) {
	while (!uart_has_rx_data(UART)) {
		if (stopwatch_elapsed_ms(start) >= REPLY_TIMEOUT_MS)
			return false;
	}
	*byte = UART_RHR(UART);
	return true;
}

/* Receives one frame; returns false on a timeout. */
static bool cmux_receive(uint8_t *dlci, uint8_t *control, uint8_t *info, uint32_t *size) {
	stopwatch_t start = stopwatch_get();
	uint8_t header[3];
	uint8_t byte = 0;
	uint8_t fcs;

	while (byte != CMUX_FLAG) {
		if (!receive_byte(start, &byte))
			return false;
	}
	do {
		if (!receive_byte(start, &header[0]))
			return false;
	} while (header[0] == CMUX_FLAG);
	for (uint32_t i = 1; i < sizeof(header); i++) {
		if (!receive_byte(start, &header[i]))
			return false;
	}
	*dlci = header[0] >> 2;
	*control = header[1] & ~CMUX_PF;
	*size = header[2] >> 1;
	for (uint32_t i = 0; i < *size; i++) {
		if (!receive_byte(start, &info[i]))
			return false;
	}
	return receive_byte(start, &fcs) && fcs == cmux_fcs(header, sizeof(header));
}

static bool cmux_open(uint8_t dlci) {
	uint8_t info[CMUX_INFO_MAX];
	uint8_t frame_dlci, control;
	uint32_t size;

	cmux_send(dlci, CMUX_SABM | CMUX_PF, NULL, 0);
	while (cmux_receive(&frame_dlci, &control, info, &size)) {
		if (frame_dlci == dlci && control == CMUX_UA)
			return true;
	}
	return false;
}

/* Sends one IPC message on dlci and receives the next frame on it; reply holds CMUX_INFO_MAX octets. */
static bool ipc_request(uint8_t dlci, const uint8_t *request, uint32_t request_size, uint8_t *reply, uint32_t *size) {
	uint8_t frame_dlci, control;

	cmux_send(dlci, CMUX_UIH, request, request_size);
	while (cmux_receive(&frame_dlci, &control, reply, size)) {
		if (frame_dlci == dlci && control == CMUX_UIH)
			return true;
	}
	return false;
}

/* Sends one IPC message and returns the length of its reply, which may span several frames, or 0 on a timeout. */
static uint32_t ipc_get_reply_length(uint8_t dlci, const uint8_t *request, uint32_t request_size) {
	uint8_t info[CMUX_INFO_MAX];
	uint8_t frame_dlci, control;
	uint32_t size;

	if (!ipc_request(dlci, request, request_size, info, &size) || size < IPC_HEADER_SIZE)
		return 0;

	uint32_t length = IPC_HEADER_SIZE + (info[4] | (info[5] << 8));
	uint32_t received = size;
	while (received < length && cmux_receive(&frame_dlci, &control, info, &size)) {
		if (frame_dlci == dlci && control == CMUX_UIH)
			received += size;
	}
	return received == length ? length : 0;
}

static bool ipc_has_reply(
	uint8_t dlci,
	const uint8_t *request,
	uint32_t request_size,
	const uint8_t *expected,
	uint32_t expected_size
) {
	uint8_t reply[CMUX_INFO_MAX];
	uint32_t size;

	return ipc_request(dlci, request, request_size, reply, &size) && size == expected_size &&
		!memcmp(reply, expected, size);
}

static bool is_indication(
	uint8_t dlci,
	uint8_t control,
	const uint8_t *info,
	uint32_t size,
	const uint8_t *expected,
	uint32_t expected_size
) {
	return dlci == INDICATION_DLCI && control == CMUX_UIH && size == expected_size && !memcmp(info, expected, size);
}

static bool wait_for_indication(const uint8_t *expected, uint32_t expected_size) {
	uint8_t info[CMUX_INFO_MAX];
	uint8_t dlci, control;
	uint32_t size;

	while (cmux_receive(&dlci, &control, info, &size)) {
		if (is_indication(dlci, control, info, size, expected, expected_size))
			return true;
	}
	return false;
}

static bool is_final_result(void) {
	static const char *const finals[] = { "\r\nOK\r\n", "\r\nERROR\r\n" };

	for (uint32_t i = 0; i < sizeof(finals) / sizeof(finals[0]); i++) {
		uint32_t length = strlen(finals[i]);
		if (reply_size >= length && !memcmp(&reply[reply_size - length], finals[i], length))
			return true;
	}
	char *error = strstr(reply, "ERROR: ");
	return error && strstr(error, "\r\n");
}

/* Collects the AT channel until the final result code, or the prompt when prompt is set. */
static bool receive_reply(bool is_prompt) {
	uint8_t info[CMUX_INFO_MAX];
	uint8_t dlci, control;
	uint32_t size;

	while (cmux_receive(&dlci, &control, info, &size)) {
		if (dlci != AT_DLCI || control != CMUX_UIH)
			continue;
		if (reply_size + size >= REPLY_MAX)
			return false;
		memcpy(&reply[reply_size], info, size);
		reply_size += size;
		reply[reply_size] = '\0';
		if (is_prompt ? strstr(reply, "> ") != NULL : is_final_result())
			return true;
	}
	return false;
}

/* Writes prefix and the decimal number to command. */
static void format_command(char *command, const char *prefix, uint32_t number) {
	char digits[10];
	uint32_t count = 0;

	do {
		digits[count++] = '0' + number % 10;
		number /= 10;
	} while (number);
	strcpy(command, prefix);
	command += strlen(prefix);
	while (count)
		*command++ = digits[--count];
	*command = '\0';
}

static void at_send(const char *text) {
	reply_size = 0;
	reply[0] = '\0';
	cmux_send(AT_DLCI, CMUX_UIH, text, strlen(text));
}

static const char *at(const char *command) {
	at_send(command);
	cmux_send(AT_DLCI, CMUX_UIH, "\r", 1);
	if (!receive_reply(false))
		return "";
	return reply;
}

static bool reply_has(const char *command, const char *expected) {
	return strstr(at(command), expected) != NULL;
}

/* Sends an AT command and waits for both its final result and the expected indication on DLCI 5. */
static bool at_has_indication(const char *command, const uint8_t *expected, uint32_t expected_size) {
	uint8_t info[CMUX_INFO_MAX];
	uint8_t dlci, control;
	uint32_t size;
	bool has_result = false;
	bool has_indication = false;

	at_send(command);
	cmux_send(AT_DLCI, CMUX_UIH, "\r", 1);
	while (!(has_result && has_indication) && cmux_receive(&dlci, &control, info, &size)) {
		if (is_indication(dlci, control, info, size, expected, expected_size)) {
			has_indication = true;
		} else if (dlci == AT_DLCI && control == CMUX_UIH && reply_size + size < REPLY_MAX) {
			memcpy(&reply[reply_size], info, size);
			reply_size += size;
			reply[reply_size] = '\0';
			has_result = is_final_result();
		}
	}
	return has_indication && strstr(reply, "\r\nOK\r\n");
}

static bool wait_for_sim(void) {
	stopwatch_t start = stopwatch_get();

	while (stopwatch_elapsed_ms(start) < SIM_READY_TIMEOUT_MS) {
		if (!reply_has("AT+CPIN?", "SIM busy") && !reply_has("AT+CPIN?", "+CME ERROR: 14"))
			return true;
	}
	return false;
}

static bool wait_for_urc(const char *urc) {
	stopwatch_t start = stopwatch_get();

	while (stopwatch_elapsed_ms(start) < ACCESSORY_TIMEOUT_MS) {
		if (reply_has("AT", urc))
			return true;
	}
	return false;
}

static void uart_select_pads(void) {
	uint32_t mux = CONFIG_FUNC_MUX_CTRL_C & ~(CONFIG_FUNC_MUX_CTRL_C_CONF_TX2_R | CONFIG_FUNC_MUX_CTRL_C_CONF_RTS2_R);

	CONFIG_FUNC_MUX_CTRL_C = mux | (V6_UART2_TX << CONFIG_FUNC_MUX_CTRL_C_CONF_TX2_R_SHIFT) |
		(W5_UART2_RTS << CONFIG_FUNC_MUX_CTRL_C_CONF_RTS2_R_SHIFT);
}

/* 3GPP TS 27.010 sections 5.4.1 and 5.4.3: the TE opens the control channel and then DLCI 1. */
static void test_multiplexer(void) {
	test_category("Multiplexer");
	uart_select_pads();
	uart_init(UART, BAUD_RATE);
	test_check("DLCI 0 opens", cmux_open(0));
	test_check("DLCI 1 opens", cmux_open(AT_DLCI));
	test_check("ATE0", reply_has("ATE0", "\r\nOK\r\n"));
	test_check("verbose errors", reply_has("AT+CMEE=2", "\r\nOK\r\n"));
	test_check("SIM answers", wait_for_sim());
}

/* 3GPP TS 27.007 section 8.3 and GSM 11.11 section 9.2.9: three wrong presentations of CHV1 block it. */
static void test_pin(void) {
	test_category("PIN");
	test_check("SIM PIN pending", reply_has("AT+CPIN?", "+CPIN: SIM PIN\r\n"));
	test_check("IMSI needs the PIN", reply_has("AT+CIMI", "+CME ERROR: SIM PIN required\r\n"));
	test_check("wrong PIN", reply_has("AT+CPIN=\"0000\"", "+CME ERROR: incorrect password\r\n"));
	test_check("two attempts left", reply_has("AT+CPINR=\"SIM PIN\"", "+CPINR: SIM PIN,2,3\r\n"));
	test_check("right PIN", reply_has("AT+CPIN=\"1234\"", "\r\nOK\r\n"));
	test_check("ready", reply_has("AT+CPIN?", "+CPIN: READY\r\n"));
	test_check("attempts restored", reply_has("AT+CPINR=\"SIM PIN\"", "+CPINR: SIM PIN,3,3\r\n"));
	test_check("no PIN pending", reply_has("AT+CPIN=\"1234\"", "+CME ERROR: operation not allowed\r\n"));
	test_check("PIN lock on", reply_has("AT+CLCK=\"SC\",2", "+CLCK: 1\r\n"));
}

/*
 * GSM 11.11 section 10.3.2: EF IMSI (6F07) holds the length, the parity nibble 9 with the first digit and the other
 * digits as BCD pairs; GSM 11.11 section 9.2.1: the response to SELECT has the size in bytes 3-4 and the ID in 5-6.
 */
static void test_files(void) {
	test_category("SIM files");
	test_check("IMSI", reply_has("AT+CIMI", "\r\n001010123456789\r\n"));
	test_check("READ BINARY of EF IMSI", reply_has("AT+CRSM=176,28423,0,0,9", "+CRSM: 144,0,\"080910101032547698\"\r\n"));
	test_check("GET RESPONSE of EF IMSI", reply_has("AT+CRSM=192,28423", "+CRSM: 144,0,\"00000009"));
	test_check("ID in the response", strstr(reply, "6F07") != NULL);
	test_check("missing file", reply_has("AT+CRSM=176,20224,0,0,1", "+CRSM: 148,4\r\n"));
	test_check("generic access", reply_has("AT+CSIM=14,\"A0A40000027F20\"", "+CSIM: 4,\"9F"));
}

/* 3GPP TS 27.007 sections 8.11 to 8.14: an entry of EF ADN written, read in two character sets and deleted. */
static void test_phonebook(void) {
	test_category("Phonebook");
	test_check("SM selected", reply_has("AT+CPBS=\"SM\"", "\r\nOK\r\n"));
	test_check("write", reply_has("AT+CPBW=1,\"+4912345\",145,\"Anna\"", "\r\nOK\r\n"));
	test_check("read", reply_has("AT+CPBR=1", "+CPBR: 1,\"+4912345\",145,\"Anna\"\r\n"));
	test_check("find", reply_has("AT+CPBF=\"an\"", "+CPBF: 1,\"+4912345\",145,\"Anna\"\r\n"));
	test_check("UCS2", reply_has("AT+CSCS=\"UCS2\"", "\r\nOK\r\n"));
	test_check("read as UCS2", reply_has("AT+CPBR=1", "+CPBR: 1,\"+4912345\",145,\"0041006E006E0061\"\r\n"));
	test_check("GSM", reply_has("AT+CSCS=\"GSM\"", "\r\nOK\r\n"));
	test_check("one used", reply_has("AT+CPBS?", "+CPBS: \"SM\",1,"));
	test_check("delete", reply_has("AT+CPBW=1", "\r\nOK\r\n"));
	test_check("deleted", reply_has("AT+CPBR=1", "\r\nOK\r\n") && !strstr(reply, "+CPBR:"));
}

/* 3GPP TS 27.005 sections 4.2 and 4.4: a PDU written after the prompt comes back unchanged. */
static void test_sms(void) {
	test_category("SMS");
	char command[32];

	test_check("PDU mode", reply_has("AT+CMGF=0", "\r\nOK\r\n"));
	format_command(command, "AT+CMGW=", SUBMIT_TPDU_LENGTH);
	at_send(command);
	cmux_send(AT_DLCI, CMUX_UIH, "\r", 1);
	test_check("prompt", receive_reply(true));
	at_send(SUBMIT_PDU);
	cmux_send(AT_DLCI, CMUX_UIH, (const char[]) { CTRL_Z }, 1);
	test_check("written", receive_reply(false) && strstr(reply, "+CMGW: ") != NULL);

	uint32_t index = 0;
	char *written = strstr(reply, "+CMGW: ");
	for (char *digit = written ? written + 7 : ""; *digit >= '0' && *digit <= '9'; digit++)
		index = index * 10 + (*digit - '0');
	format_command(command, "AT+CMGR=", index);
	test_check("read back", reply_has(command, "+CMGR: 2,,19\r\n" SUBMIT_PDU "\r\n"));
	format_command(command, "AT+CMGD=", index);
	test_check("delete", reply_has(command, "\r\nOK\r\n"));
	test_check("sending needs the network", reply_has("AT+CMSS=1", "+CMS ERROR: 331\r\n"));
}

/* Siemens R75 AT^SPIC, AT^SCKS and AT^SCID. */
static void test_siemens(void) {
	test_category("Siemens commands");
	test_check("PIN attempts", reply_has("AT^SPIC=\"SC\"", "^SPIC: 3,10\r\n"));
	test_check("card present", reply_has("AT^SCKS?", "^SCKS: 0,1\r\n"));
	test_check("card ID", reply_has("AT^SCID", "^SCID: "));
}

/*
 * 3GPP TS 27.007 sections 6.7, 7.11, 7.13 and 7.15: the bearer is a TA setting; call actions need a call or the
 * network.
 */
static void test_call_control(void) {
	test_category("Call control");
	at("AT+CBST=71");
	test_check("bearer read", reply_has("AT+CBST?", "+CBST: 71,0,1\r\n"));
	test_check("no call to hold", reply_has("AT+CHLD=1", "+CME ERROR: operation not allowed\r\n"));
	test_check("forwarding needs the network", reply_has("AT+CCFC=0,2", "+CME ERROR: no network service\r\n"));
	at("AT+CUSD=1");
	test_check("USSD reporting read", reply_has("AT+CUSD?", "+CUSD: 1\r\n"));
	test_check("USSD needs the network", reply_has("AT+CUSD=1,\"*100#\"", "+CME ERROR: no network service\r\n"));
}

/*
 * 3GPP TS 27.007 sections 10.1.1, 10.1.4, 10.1.9, 10.1.10 and 10.1.20, R75 AT^SGDCONT: a context defined by +CGDCONT
 * is one of the Siemens contexts; attaching reports the GPRS registration, activation needs the network.
 */
static void test_gprs(void) {
	test_category("GPRS");
	at("AT+CGDCONT=1,\"IP\",\"internet\"");
	test_check("read", reply_has("AT+CGDCONT?", "+CGDCONT: 1,\"IP\",\"internet\",\"\",0,0\r\n"));
	test_check("Siemens view", reply_has("AT^SGDCONT?", "^SGDCONT: 1,\"IP\",\"internet\",\"\",0,0\r\n"));
	at("AT+CGQREQ=1,1,2,3,4,31");
	test_check("QoS read", reply_has("AT+CGQREQ?", "+CGQREQ: 1,1,2,3,4,31\r\n"));
	at("AT+CGREG=1");
	at("AT+CGATT=1");
	test_check("registration URC", reply_has("AT", "+CGREG: 1\r\n"));
	test_check("attached", reply_has("AT+CGATT?", "+CGATT: 1\r\n"));
	test_check("activation needs the network", reply_has("AT+CGACT=1,1", "+CME ERROR: no network service\r\n"));
	test_check("detach", reply_has("AT+CGATT=0", "\r\nOK\r\n"));
	at("AT+CGDCONT=1");
	test_check("undefined", reply_has("AT+CGDCONT?", "\r\nOK\r\n") && !strstr(reply, "+CGDCONT:"));
}

/* 3GPP TS 27.007 sections 8.15 and 8.16: the ME clock keeps the set time and zone; the alarm keeps its time. */
static void test_clock(void) {
	test_category("Clock");
	at("AT+CCLK=\"26/12/25,10:20:30+12\"");
	test_check("read", reply_has("AT+CCLK?", "+CCLK: \"26/12/25,10:20:3"));
	test_check("time zone", strstr(reply, "+12\"\r\n") != NULL);
	at("AT+CALA=\"07:30\"");
	test_check("alarm read", reply_has("AT+CALA?", "+CALA: \"07:30\",1,"));
}

/* TC35i AT^SALS and R75 AT^SNFS. */
static void test_siemens_settings(void) {
	test_category("Siemens settings");
	at("AT^SALS=1,2");
	test_check("line read", reply_has("AT^SALS?", "^SALS: 1,2\r\n"));
	test_check("handsfree needs an accessory", reply_has("AT^SNFS=1", "+CME ERROR: operation not allowed\r\n"));
}

/*
 * R75 AT^SACD: in mode 3 the SX1 modem reports the USB cable on the IO connector as ^SACD: 3,15,<state>
 * (linux-on-sx1 doc/sx1.ipc.ods, real SX1 traffic).
 */
static void test_usb_cable(void) {
	test_category("USB cable");
	at("AT^SACD=3");
	test_set_accessory("none");
	test_check("unplugged", wait_for_urc("^SACD: 3,15,0\r\n"));
	test_set_accessory("usb-cable");
	test_check("plugged", wait_for_urc("^SACD: 3,15,1\r\n"));
}

/*
 * linux-on-sx1 doc/sx1.ipc.ods, sheet Sound: the sound driver sends [0, group, command, 0, length] and its data,
 * and the modem answers [1, group, command, 0, 0, 0]; the requests and replies are taken from that traffic of a real
 * SX1.
 */
static void test_sound(void) {
	static const uint8_t set_audio_device[] = { 0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x00, 0x00 };
	static const uint8_t set_audio_device_reply[] = { 0x01, 0x00, 0x01, 0x00, 0x00, 0x00 };
	static const uint8_t dac_open_default[] = { 0x00, 0x00, 0x03, 0x00, 0x04, 0x00, 0x07, 0x00, 0x04, 0x00 };
	static const uint8_t dac_open_default_reply[] = { 0x01, 0x00, 0x03, 0x00, 0x00, 0x00 };
	static const uint8_t pcm_close[] = { 0x00, 0x01, 0x02, 0x00, 0x00, 0x00 };
	static const uint8_t pcm_close_reply[] = { 0x01, 0x01, 0x02, 0x00, 0x00, 0x00 };

	test_category("Sound IPC");
	test_check("DLCI 6 opens", cmux_open(SOUND_DLCI));
	test_check("set audio device", ipc_has_reply(SOUND_DLCI, set_audio_device, sizeof(set_audio_device),
		set_audio_device_reply, sizeof(set_audio_device_reply)));
	test_check("open DAC", ipc_has_reply(SOUND_DLCI, dac_open_default, sizeof(dac_open_default),
		dac_open_default_reply, sizeof(dac_open_default_reply)));
	test_check("close PCM", ipc_has_reply(SOUND_DLCI, pcm_close, sizeof(pcm_close), pcm_close_reply,
		sizeof(pcm_close_reply)));
}

/*
 * linux-on-sx1 doc/sx1.ipc.ods: PowerUpRtcSetupReq (group 9, command 9) carries second, minute, hour, day, month,
 * year and day of the week as 16-bit words and one more octet, as the SX1 Symbian image sends it after its time
 * dialog; PowerUpRtcTransferReq returns the same words. The modem has one clock, which +CCLK reads too.
 */
static void test_rtc(void) {
	static const uint8_t rtc_setup[] = {
		0x00, 0x09, 0x09, 0xFF, 0x0F, 0x00,
		0x00, 0x00, 0x1B, 0x00, 0x05, 0x00, 0x1A, 0x00, 0x0C, 0x00, 0xEA, 0x07, 0x06, 0x00, 0x0C,
	};
	static const uint8_t rtc_setup_reply[] = { 0x01, 0x09, 0x09, 0x30, 0x00, 0x00 };
	static const uint8_t rtc_transfer[] = { 0x00, 0x09, 0x03, 0xFF, 0x00, 0x00 };
	static const uint8_t rtc_transfer_header[] = { 0x01, 0x09, 0x03, 0x30, 0x0E, 0x00 };
	/* 27 minutes past 5, 26 December 2026, a Saturday; the seconds word precedes it. */
	static const uint8_t rtc_transfer_time[] = {
		0x1B, 0x00, 0x05, 0x00, 0x1A, 0x00, 0x0C, 0x00, 0xEA, 0x07, 0x06, 0x00,
	};
	uint32_t time_offset = sizeof(rtc_transfer_header) + sizeof(uint16_t);
	uint8_t reply[CMUX_INFO_MAX] = { 0 };
	uint32_t size;

	test_category("IPC clock");
	test_check("DLCI 4 opens", cmux_open(IPC_DLCI));
	test_check("setup", ipc_has_reply(IPC_DLCI, rtc_setup, sizeof(rtc_setup), rtc_setup_reply,
		sizeof(rtc_setup_reply)));
	test_check("transfer", ipc_request(IPC_DLCI, rtc_transfer, sizeof(rtc_transfer), reply, &size) &&
		size == time_offset + sizeof(rtc_transfer_time) &&
		!memcmp(reply, rtc_transfer_header, sizeof(rtc_transfer_header)));
	test_check("transfer time", !memcmp(&reply[time_offset], rtc_transfer_time, sizeof(rtc_transfer_time)) &&
		reply[sizeof(rtc_transfer_header)] < 5);
	test_check("+CCLK", reply_has("AT+CCLK?", "+CCLK: \"26/12/26,05:27:0"));
}

/*
 * linux-on-sx1 doc/sx1.ipc.ods: after PowerUpIndicationObserverOkReq the modem sends its indications on DLCI 5;
 * SimStateRes (group 3, command 0) reports 7 for a ready SIM, RssiNetworkBarsRes (group 7, command 0) carries the
 * network bars, 4 in the recorded traffic. Without the network, after +CFUN=4 (3GPP TS 27.007 section 8.2), there are
 * no bars.
 */
static void test_indications(void) {
	static const uint8_t observer_ok[] = { 0x00, 0x09, 0x0B, 0xFF, 0x00, 0x00 };
	static const uint8_t observer_ok_reply[] = { 0x01, 0x09, 0x0B, 0x30, 0x00, 0x00 };
	static const uint8_t sim_ready[] = { 0x02, 0x03, 0x00, 0xFF, 0x02, 0x00, 0x07, 0x00 };
	static const uint8_t bars_4[] = { 0x02, 0x07, 0x00, 0xFF, 0x02, 0x00, 0x04, 0x00 };
	static const uint8_t bars_0[] = { 0x02, 0x07, 0x00, 0xFF, 0x02, 0x00, 0x00, 0x00 };

	test_category("IPC indications");
	test_check("DLCI 5 opens", cmux_open(INDICATION_DLCI));
	test_check("observer ready", ipc_has_reply(IPC_DLCI, observer_ok, sizeof(observer_ok), observer_ok_reply,
		sizeof(observer_ok_reply)));
	test_check("SIM ready", wait_for_indication(sim_ready, sizeof(sim_ready)));
	test_check("network bars", wait_for_indication(bars_4, sizeof(bars_4)));
	test_check("radio off", at_has_indication("AT+CFUN=4", bars_0, sizeof(bars_0)));
	test_check("radio on", at_has_indication("AT+CFUN=1", bars_4, sizeof(bars_4)));
}

/*
 * linux-on-sx1 doc/sx1.ipc.ods: PowerUpGetSwStartupReasonReq returns 0x64 on a real SX1;
 * PowerOffSetSwStartupReasonReq (group 10, command 4) stores the reason the software reports at its next start, as
 * the Linux image does before it reboots.
 */
static void test_startup_reason(void) {
	static const uint8_t get_reason[] = { 0x00, 0x09, 0x08, 0xFF, 0x00, 0x00 };
	static const uint8_t default_reason[] = { 0x01, 0x09, 0x08, 0x30, 0x02, 0x00, 0x64, 0x00 };
	static const uint8_t set_reason[] = { 0x00, 0x0A, 0x04, 0xFF, 0x02, 0x00, 0x2A, 0x00 };
	static const uint8_t set_reason_reply[] = { 0x01, 0x0A, 0x04, 0x30, 0x00, 0x00 };
	static const uint8_t stored_reason[] = { 0x01, 0x09, 0x08, 0x30, 0x02, 0x00, 0x2A, 0x00 };

	test_category("IPC startup reason");
	test_check("default", ipc_has_reply(IPC_DLCI, get_reason, sizeof(get_reason), default_reason,
		sizeof(default_reason)));
	test_check("set", ipc_has_reply(IPC_DLCI, set_reason, sizeof(set_reason), set_reason_reply,
		sizeof(set_reason_reply)));
	test_check("stored", ipc_has_reply(IPC_DLCI, get_reason, sizeof(get_reason), stored_reason,
		sizeof(stored_reason)));
}

/*
 * linux-on-sx1 doc/sx1.ipc.ods: SimGetDomesticLanguageReq returns 0x10 on a real SX1 and SimSetDomesticLanguageReq
 * changes it; PowerOffSetOfflineModeStateReq (group 10, command 5) and PowerUpGetOfflineModeStateReq (group 9,
 * command 12) write and read one octet.
 */
static void test_ipc_settings(void) {
	static const uint8_t get_language[] = { 0x00, 0x03, 0x06, 0xFF, 0x00, 0x00 };
	static const uint8_t default_language[] = { 0x01, 0x03, 0x06, 0x30, 0x01, 0x00, 0x10 };
	static const uint8_t set_language[] = { 0x00, 0x03, 0x07, 0xFF, 0x01, 0x00, 0x05 };
	static const uint8_t set_language_reply[] = { 0x01, 0x03, 0x07, 0x30, 0x00, 0x00 };
	static const uint8_t stored_language[] = { 0x01, 0x03, 0x06, 0x30, 0x01, 0x00, 0x05 };
	static const uint8_t get_offline[] = { 0x00, 0x09, 0x0C, 0xFF, 0x00, 0x00 };
	static const uint8_t set_offline[] = { 0x00, 0x0A, 0x05, 0xFF, 0x01, 0x00, 0x01 };
	static const uint8_t set_offline_reply[] = { 0x01, 0x0A, 0x05, 0x30, 0x00, 0x00 };
	static const uint8_t stored_offline[] = { 0x01, 0x09, 0x0C, 0x30, 0x01, 0x00, 0x01 };

	test_category("IPC settings");
	test_check("default language", ipc_has_reply(IPC_DLCI, get_language, sizeof(get_language), default_language,
		sizeof(default_language)));
	test_check("set language", ipc_has_reply(IPC_DLCI, set_language, sizeof(set_language), set_language_reply,
		sizeof(set_language_reply)));
	test_check("stored language", ipc_has_reply(IPC_DLCI, get_language, sizeof(get_language), stored_language,
		sizeof(stored_language)));
	test_check("set offline mode", ipc_has_reply(IPC_DLCI, set_offline, sizeof(set_offline), set_offline_reply,
		sizeof(set_offline_reply)));
	test_check("stored offline mode", ipc_has_reply(IPC_DLCI, get_offline, sizeof(get_offline), stored_offline,
		sizeof(stored_offline)));
}

/*
 * linux-on-sx1 doc/sx1.ipc.ods gives the reply lengths of the requests that return data: SimActivePendingLockTypeReq 8,
 * SimGetSimlockStatusReq 8, DevMenuEnabledReq 7, DevMenuResetExitsReq 7 and BtBdDataFromEElite 66 octets.
 */
static void test_ipc_reply_lengths(void) {
	static const uint8_t pending_lock[] = { 0x00, 0x03, 0x04, 0xFF, 0x00, 0x00 };
	static const uint8_t simlock_status[] = { 0x00, 0x03, 0x08, 0xFF, 0x00, 0x00 };
	static const uint8_t dev_menu_enabled[] = { 0x00, 0x06, 0x00, 0xFF, 0x00, 0x00 };
	static const uint8_t dev_menu_reset_exits[] = { 0x00, 0x06, 0x1C, 0xFF, 0x00, 0x00 };
	static const uint8_t bt_data[] = { 0x00, 0x08, 0x00, 0xFF, 0x00, 0x00 };

	test_category("IPC reply lengths");
	test_eq_u32("pending lock type", 8, ipc_get_reply_length(IPC_DLCI, pending_lock, sizeof(pending_lock)));
	test_eq_u32("SIM-lock status", 8, ipc_get_reply_length(IPC_DLCI, simlock_status, sizeof(simlock_status)));
	test_eq_u32("service menu enabled", 7, ipc_get_reply_length(IPC_DLCI, dev_menu_enabled, sizeof(dev_menu_enabled)));
	test_eq_u32("service menu reset exits", 7, ipc_get_reply_length(IPC_DLCI, dev_menu_reset_exits,
		sizeof(dev_menu_reset_exits)));
	test_eq_u32("Bluetooth data", 66, ipc_get_reply_length(IPC_DLCI, bt_data, sizeof(bt_data)));
}

int main(void) {
	test_start("GSM modem test");
	test_multiplexer();
	test_pin();
	test_files();
	test_phonebook();
	test_sms();
	test_siemens();
	test_call_control();
	test_gprs();
	test_clock();
	test_siemens_settings();
	test_usb_cable();
	test_sound();
	test_rtc();
	test_indications();
	test_startup_reason();
	test_ipc_settings();
	test_ipc_reply_lengths();
	return test_finish();
}

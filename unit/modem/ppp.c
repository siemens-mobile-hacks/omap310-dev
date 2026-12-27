#include <omap.h>
#include <stopwatch.h>
#include <string.h>
#include <uart.h>

#include "test.h"
#include "modem.h"

/* The network bts: the GGSN gives addresses from 172.16.32.0/24 and answers on its tunnel address 172.16.32.1. */
#define PPP_TIMEOUT_MS			60000
#define PING_ATTEMPTS			3
static const uint8_t PING_TARGET[4] = { 172, 16, 32, 1 };

/* RFC 1662 sections 3.1, 4.2 and C.2: flag, control escape, address and control fields, FCS. */
#define HDLC_FLAG				0x7E
#define HDLC_ESCAPE				0x7D
#define HDLC_ESCAPE_BIT			0x20
#define HDLC_ADDRESS			0xFF
#define HDLC_CONTROL			0x03
#define HDLC_FCS_POLYNOMIAL		0x8408
#define HDLC_FCS_INIT			0xFFFF
#define HDLC_FCS_GOOD			0xF0B8
/* 3GPP TS 27.010 section 5.7.2: the default N1 of the basic option. */
#define CMUX_N1					31

#define PPP_FRAME_MAX			256
#define PPP_HEADER_SIZE			4
#define PPP_OPTION_HEADER_SIZE	2

enum ppp_protocol {
	PPP_IP = 0x0021,
	PPP_IPCP = 0x8021,
	PPP_LCP = 0xC021,
	PPP_PAP = 0xC023,
};

/* RFC 1661 section 5. */
enum ppp_code {
	PPP_CONFIGURE_REQUEST = 1,
	PPP_CONFIGURE_ACK = 2,
	PPP_CONFIGURE_NAK = 3,
	PPP_CONFIGURE_REJECT = 4,
	PPP_TERMINATE_REQUEST = 5,
	PPP_TERMINATE_ACK = 6,
};

/* RFC 1334 section 2.2. */
enum pap_code {
	PAP_AUTHENTICATE_REQUEST = 1,
	PAP_AUTHENTICATE_ACK = 2,
};

/* RFC 1661 section 6. */
enum lcp_option {
	LCP_ACCM = 2,
	LCP_AUTHENTICATION = 3,
	LCP_MAGIC = 5,
};

/* RFC 1332 section 3.3 and RFC 1877 section 1. */
enum ipcp_option {
	IPCP_ADDRESS = 3,
	IPCP_PRIMARY_DNS = 129,
};

/* RFC 791 and RFC 792: an IPv4 header without options and an ICMP echo. */
#define IP_HEADER_SIZE			20
#define IP_PROTOCOL_ICMP		1
#define IP_TTL					64
#define ICMP_ECHO_REQUEST		8
#define ICMP_ECHO_REPLY			0
#define ICMP_HEADER_SIZE		8
#define PING_IDENTIFIER			0x5831
#define PING_PAYLOAD			"SX1 ping"

struct ppp_packet {
	uint16_t protocol;
	uint8_t code;
	uint8_t id;
	uint8_t data[PPP_FRAME_MAX];
	uint32_t size;
};

static uint8_t rx_data[CMUX_INFO_MAX];
static uint32_t rx_size;
static uint32_t rx_position;
static uint8_t address[4];

static uint16_t ppp_fcs(uint16_t fcs, const uint8_t *data, uint32_t size) {
	for (uint32_t i = 0; i < size; i++) {
		fcs ^= data[i];
		for (int bit = 0; bit < 8; bit++)
			fcs = (fcs & 1) ? (fcs >> 1) ^ HDLC_FCS_POLYNOMIAL : fcs >> 1;
	}
	return fcs;
}

static void put_escaped(uint8_t *frame, uint32_t *size, uint8_t byte) {
	if (byte == HDLC_FLAG || byte == HDLC_ESCAPE || byte < HDLC_ESCAPE_BIT) {
		frame[(*size)++] = HDLC_ESCAPE;
		byte ^= HDLC_ESCAPE_BIT;
	}
	frame[(*size)++] = byte;
}

/* RFC 1662 sections 3.1 and 7.1: a frame with every control character escaped, in UIH frames of N1 octets. */
static void ppp_send(uint16_t protocol, const uint8_t *info, uint32_t size) {
	uint8_t plain[PPP_FRAME_MAX];
	uint8_t frame[2 * PPP_FRAME_MAX + 2];
	uint32_t plain_size = 0;
	uint32_t frame_size = 0;

	plain[plain_size++] = HDLC_ADDRESS;
	plain[plain_size++] = HDLC_CONTROL;
	plain[plain_size++] = protocol >> 8;
	plain[plain_size++] = protocol & 0xFF;
	memcpy(&plain[plain_size], info, size);
	plain_size += size;
	uint16_t fcs = ~ppp_fcs(HDLC_FCS_INIT, plain, plain_size);
	plain[plain_size++] = fcs & 0xFF;
	plain[plain_size++] = fcs >> 8;

	frame[frame_size++] = HDLC_FLAG;
	for (uint32_t i = 0; i < plain_size; i++)
		put_escaped(frame, &frame_size, plain[i]);
	frame[frame_size++] = HDLC_FLAG;
	for (uint32_t offset = 0; offset < frame_size; offset += CMUX_N1) {
		uint32_t chunk = frame_size - offset < CMUX_N1 ? frame_size - offset : CMUX_N1;
		cmux_send(AT_DLCI, CMUX_UIH, &frame[offset], chunk);
	}
}

static void ppp_send_control(uint16_t protocol, uint8_t code, uint8_t id, const uint8_t *data, uint32_t size) {
	uint8_t packet[PPP_FRAME_MAX];

	packet[0] = code;
	packet[1] = id;
	packet[2] = (PPP_HEADER_SIZE + size) >> 8;
	packet[3] = (PPP_HEADER_SIZE + size) & 0xFF;
	memcpy(&packet[PPP_HEADER_SIZE], data, size);
	ppp_send(protocol, packet, PPP_HEADER_SIZE + size);
}

/* Splits a received frame into the protocol and, for a control protocol, the code, identifier and data. */
static bool ppp_parse(const uint8_t *frame, uint32_t size, struct ppp_packet *packet) {
	if (size < 6 || ppp_fcs(HDLC_FCS_INIT, frame, size) != HDLC_FCS_GOOD)
		return false;
	if (frame[0] != HDLC_ADDRESS || frame[1] != HDLC_CONTROL)
		return false;
	packet->protocol = (frame[2] << 8) | frame[3];
	const uint8_t *info = &frame[4];
	uint32_t info_size = size - 4 - 2;
	if (packet->protocol == PPP_IP) {
		memcpy(packet->data, info, info_size);
		packet->size = info_size;
		return true;
	}
	if (info_size < PPP_HEADER_SIZE)
		return false;
	uint32_t length = (info[2] << 8) | info[3];
	if (length < PPP_HEADER_SIZE || length > info_size)
		return false;
	packet->code = info[0];
	packet->id = info[1];
	packet->size = length - PPP_HEADER_SIZE;
	memcpy(packet->data, &info[PPP_HEADER_SIZE], packet->size);
	return true;
}

/* Receives the next PPP frame on the AT channel within the timeout. */
static bool ppp_receive(struct ppp_packet *packet, uint32_t timeout_ms) {
	stopwatch_t start = stopwatch_get();
	uint8_t frame[PPP_FRAME_MAX];
	uint32_t size = 0;
	bool is_escaped = false;
	uint8_t dlci, control;

	while (stopwatch_elapsed_ms(start) < timeout_ms) {
		if (rx_position == rx_size) {
			rx_position = 0;
			if (!cmux_receive(&dlci, &control, rx_data, &rx_size) || dlci != AT_DLCI || control != CMUX_UIH)
				rx_size = 0;
			continue;
		}
		uint8_t byte = rx_data[rx_position++];
		if (byte == HDLC_FLAG) {
			if (size && ppp_parse(frame, size, packet))
				return true;
			size = 0;
			is_escaped = false;
		} else if (byte == HDLC_ESCAPE) {
			is_escaped = true;
		} else if (size < sizeof(frame)) {
			frame[size++] = is_escaped ? byte ^ HDLC_ESCAPE_BIT : byte;
			is_escaped = false;
		}
	}
	return false;
}

static bool has_option(const struct ppp_packet *packet, const uint8_t *expected, uint32_t expected_size) {
	for (uint32_t offset = 0; offset + PPP_OPTION_HEADER_SIZE <= packet->size;) {
		uint32_t option_size = packet->data[offset + 1];
		if (option_size < PPP_OPTION_HEADER_SIZE)
			return false;
		if (option_size == expected_size && !memcmp(&packet->data[offset], expected, expected_size))
			return true;
		offset += option_size;
	}
	return false;
}

/* RFC 1661 section 4: both ends acknowledge each other's Configure-Request; the modem asks for PAP. */
static bool lcp_open(void) {
	static const uint8_t request[] = { LCP_ACCM, 6, 0, 0, 0, 0, LCP_MAGIC, 6, 0x12, 0x34, 0x56, 0x78 };
	static const uint8_t pap[] = { LCP_AUTHENTICATION, 4, PPP_PAP >> 8, PPP_PAP & 0xFF };
	struct ppp_packet packet;
	bool is_acked = false;
	bool is_peer_acked = false;
	bool has_pap = false;

	ppp_send_control(PPP_LCP, PPP_CONFIGURE_REQUEST, 1, request, sizeof(request));
	while (!is_acked || !is_peer_acked) {
		if (!ppp_receive(&packet, REPLY_TIMEOUT_MS) || packet.protocol != PPP_LCP)
			return false;
		if (packet.code == PPP_CONFIGURE_ACK) {
			is_acked = packet.id == 1;
		} else if (packet.code == PPP_CONFIGURE_REQUEST) {
			has_pap = has_option(&packet, pap, sizeof(pap));
			ppp_send_control(PPP_LCP, PPP_CONFIGURE_ACK, packet.id, packet.data, packet.size);
			is_peer_acked = true;
		} else {
			return false;
		}
	}
	return has_pap;
}

/* RFC 1334 section 2.2: the Peer-ID and Password go to the network with the PDP context. */
static bool pap_login(void) {
	static const uint8_t request[] = { 4, 'u', 's', 'e', 'r', 4, 'p', 'a', 's', 's' };
	struct ppp_packet packet;

	ppp_send_control(PPP_PAP, PAP_AUTHENTICATE_REQUEST, 1, request, sizeof(request));
	return ppp_receive(&packet, REPLY_TIMEOUT_MS) && packet.protocol == PPP_PAP &&
		packet.code == PAP_AUTHENTICATE_ACK && packet.id == 1;
}

static void ipcp_send_request(uint8_t id, const uint8_t *dns) {
	uint8_t request[2 * (PPP_OPTION_HEADER_SIZE + 4)] = { IPCP_ADDRESS, 6 };
	uint32_t size = PPP_OPTION_HEADER_SIZE + 4;

	memcpy(&request[PPP_OPTION_HEADER_SIZE], address, 4);
	if (dns) {
		request[size++] = IPCP_PRIMARY_DNS;
		request[size++] = 6;
		memcpy(&request[size], dns, 4);
		size += 4;
	}
	ppp_send_control(PPP_IPCP, PPP_CONFIGURE_REQUEST, id, request, size);
}

/*
 * RFC 1332 section 3.3 and RFC 1877 section 1: the modem answers address 0.0.0.0 with the address of the PDP context
 * by Configure-Nak, then acknowledges it; the DNS server comes the same way or is rejected.
 */
static bool ipcp_open(void) {
	stopwatch_t start = stopwatch_get();
	struct ppp_packet packet;
	uint8_t dns[4] = { 0 };
	bool has_dns = true;
	bool is_acked = false;
	bool is_peer_acked = false;
	uint8_t id = 1;

	memset(address, 0, sizeof(address));
	ipcp_send_request(id, dns);
	while (!is_acked || !is_peer_acked) {
		if (stopwatch_elapsed_ms(start) >= PPP_TIMEOUT_MS)
			return false;
		if (!ppp_receive(&packet, REPLY_TIMEOUT_MS) || packet.protocol != PPP_IPCP)
			continue;
		if (packet.code == PPP_CONFIGURE_REQUEST) {
			ppp_send_control(PPP_IPCP, PPP_CONFIGURE_ACK, packet.id, packet.data, packet.size);
			is_peer_acked = true;
		} else if (packet.code == PPP_CONFIGURE_ACK && packet.id == id) {
			is_acked = true;
		} else if (packet.code == PPP_CONFIGURE_NAK && packet.id == id) {
			for (uint32_t offset = 0; offset + PPP_OPTION_HEADER_SIZE + 4 <= packet.size; offset += 6) {
				uint8_t *value = packet.data[offset] == IPCP_ADDRESS ? address : dns;
				memcpy(value, &packet.data[offset + PPP_OPTION_HEADER_SIZE], 4);
			}
			ipcp_send_request(++id, has_dns ? dns : NULL);
		} else if (packet.code == PPP_CONFIGURE_REJECT && packet.id == id) {
			has_dns = false;
			ipcp_send_request(++id, NULL);
		}
	}
	return address[0] != 0;
}

static uint16_t ip_checksum(const uint8_t *data, uint32_t size) {
	uint32_t sum = 0;

	for (uint32_t i = 0; i < size; i += 2)
		sum += (data[i] << 8) | (i + 1 < size ? data[i + 1] : 0);
	while (sum >> 16)
		sum = (sum & 0xFFFF) + (sum >> 16);
	return ~sum;
}

static void ping_send(uint16_t sequence) {
	uint8_t packet[IP_HEADER_SIZE + ICMP_HEADER_SIZE + sizeof(PING_PAYLOAD) - 1] = { 0x45 };
	uint8_t *icmp = &packet[IP_HEADER_SIZE];

	packet[2] = sizeof(packet) >> 8;
	packet[3] = sizeof(packet) & 0xFF;
	packet[8] = IP_TTL;
	packet[9] = IP_PROTOCOL_ICMP;
	memcpy(&packet[12], address, 4);
	memcpy(&packet[16], PING_TARGET, 4);
	uint16_t checksum = ip_checksum(packet, IP_HEADER_SIZE);
	packet[10] = checksum >> 8;
	packet[11] = checksum & 0xFF;
	icmp[0] = ICMP_ECHO_REQUEST;
	icmp[4] = PING_IDENTIFIER >> 8;
	icmp[5] = PING_IDENTIFIER & 0xFF;
	icmp[6] = sequence >> 8;
	icmp[7] = sequence & 0xFF;
	memcpy(&icmp[ICMP_HEADER_SIZE], PING_PAYLOAD, sizeof(PING_PAYLOAD) - 1);
	checksum = ip_checksum(icmp, sizeof(packet) - IP_HEADER_SIZE);
	icmp[2] = checksum >> 8;
	icmp[3] = checksum & 0xFF;
	ppp_send(PPP_IP, packet, sizeof(packet));
}

static bool is_echo_reply(const struct ppp_packet *packet, uint16_t sequence) {
	const uint8_t *icmp = &packet->data[IP_HEADER_SIZE];

	return packet->protocol == PPP_IP && packet->size >= IP_HEADER_SIZE + ICMP_HEADER_SIZE &&
		packet->data[9] == IP_PROTOCOL_ICMP && !memcmp(&packet->data[12], PING_TARGET, 4) &&
		icmp[0] == ICMP_ECHO_REPLY && ((icmp[4] << 8) | icmp[5]) == PING_IDENTIFIER &&
		((icmp[6] << 8) | icmp[7]) == sequence;
}

/* RFC 792: the target answers an ICMP echo request that went through SNDCP, LLC and RLC/MAC. */
static bool ping(void) {
	struct ppp_packet packet;

	for (uint16_t sequence = 1; sequence <= PING_ATTEMPTS; sequence++) {
		ping_send(sequence);
		stopwatch_t start = stopwatch_get();
		while (stopwatch_elapsed_ms(start) < 2 * REPLY_TIMEOUT_MS) {
			if (ppp_receive(&packet, REPLY_TIMEOUT_MS) && is_echo_reply(&packet, sequence))
				return true;
		}
	}
	return false;
}

/* RFC 1661 section 5.5: Terminate-Request ends the link, the modem answers and leaves the online data state. */
static bool lcp_terminate(void) {
	struct ppp_packet packet;

	ppp_send_control(PPP_LCP, PPP_TERMINATE_REQUEST, 2, NULL, 0);
	while (ppp_receive(&packet, REPLY_TIMEOUT_MS)) {
		if (packet.protocol == PPP_LCP && packet.code == PPP_TERMINATE_ACK && packet.id == 2)
			return true;
	}
	return false;
}

/*
 * 3GPP TS 27.007 section 10.2.1.1: D*99***<cid># runs PPP over the context, ITU-T V.250 5.7.1 result codes. The end
 * of the link deactivates the context, and a second call activates it again.
 */
static void test_ppp(const char *dial) {
	test_check("dial connects", strstr(at_wait(dial, PPP_TIMEOUT_MS), "\r\nCONNECT\r\n") != NULL);
	test_check("LCP opens with PAP", lcp_open());
	test_check("PAP accepted", pap_login());
	test_check("IPCP gives an address", ipcp_open());
	test_check("ping answered", ping());
	test_check("link terminated", lcp_terminate());
	reply_size = 0;
	test_check("NO CARRIER", receive_reply(false) && strstr(reply, "\r\nNO CARRIER\r\n"));
	test_check("context deactivated", wait_for_reply("AT+CGACT?", "+CGACT: 1,0", PPP_TIMEOUT_MS));
}

int main(void) {
	test_start("GSM modem PPP test");
	uart_select_pads();
	uart_init(UART, BAUD_RATE);
	test_check("DLCI 0 opens", cmux_open(0));
	test_check("DLCI 1 opens", cmux_open(AT_DLCI));
	test_check("ATE0", reply_has("ATE0", "\r\nOK\r\n"));
	test_check("numeric errors", reply_has("AT+CMEE=1", "\r\nOK\r\n"));
	test_check("SIM answers", wait_for_sim());
	test_category("PPP");
	test_check("registered", wait_for_reply("AT+CREG?", "+CREG: 0,1", PPP_TIMEOUT_MS));
	test_check("context defined", reply_has("AT+CGDCONT=1,\"IP\",\"internet\"", "\r\nOK\r\n"));
	test_ppp("ATD*99***1#");
	test_category("PPP again");
	test_ppp("AT+CGDATA=\"PPP\",1");
	return test_finish();
}

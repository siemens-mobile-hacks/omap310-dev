#pragma once

#include <stdint.h>

/*
 * The subset of the preloader89 protocol that the BSL serves: HELLO, WRITE of raw data and GO, no optional features.
 * On the wire a request is PRELOADER_SYNC, the header and payload_size bytes of payload. memory_crc is the CRC32 that
 * memory_size bytes at address must have after the write; argument is the entry point of GO. The answer to HELLO is
 * preloader_info_t, which is also sent once at start; any other answer is one preloader_status byte.
 */
#define PRELOADER_PROTOCOL_VERSION	2
#define PRELOADER_SYNC				0x89

enum preloader_command {
	PRELOADER_GO = 'G',
	PRELOADER_HELLO = 'H',
	PRELOADER_WRITE = 'W',
};

enum preloader_encoding {
	PRELOADER_ENCODING_RAW,
};

enum preloader_status {
	PRELOADER_NAK = 0x1C,
	PRELOADER_OK = 0xC1,
};

typedef struct preloader_request_t preloader_request_t;
typedef struct preloader_info_t preloader_info_t;

struct preloader_request_t {
	uint8_t command;
	uint8_t encoding;
	uint16_t payload_size;
	uint32_t address;
	uint32_t memory_size;
	uint32_t memory_crc;
	uint32_t argument;
	uint32_t crc;
};

struct preloader_info_t {
	uint8_t version;
	uint8_t features;
	uint16_t max_payload_size;
	uint32_t crc;
};

_Static_assert(sizeof(preloader_request_t) == 24, "preloader request layout");
_Static_assert(sizeof(preloader_info_t) == 8, "preloader info layout");

#include "crc32.h"

/* The zlib CRC32. */
#define CRC32_POLYNOMIAL	0xEDB88320

uint32_t crc32_update(uint32_t crc, const void *data, uint32_t size) {
	const uint8_t *bytes = data;

	for (uint32_t i = 0; i < size; i++) {
		crc ^= bytes[i];
		for (int bit = 0; bit < 8; bit++)
			crc = (crc & 1) ? ((crc >> 1) ^ CRC32_POLYNOMIAL) : (crc >> 1);
	}
	return crc;
}

uint32_t crc32(const void *data, uint32_t size) {
	return ~crc32_update(CRC32_INITIAL_VALUE, data, size);
}

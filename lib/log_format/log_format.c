/* SPDX-License-Identifier: MIT */
#include <rfc/log_format.h>

uint16_t rfc_log_crc16(const void *data, size_t len)
{
	const uint8_t *bytes = data;
	uint16_t crc = 0xFFFF;

	for (size_t i = 0; i < len; i++) {
		crc ^= (uint16_t)(bytes[i] << 8);
		for (int bit = 0; bit < 8; bit++) {
			crc = (crc & 0x8000) ? (uint16_t)((crc << 1) ^ 0x1021)
					     : (uint16_t)(crc << 1);
		}
	}

	return crc;
}

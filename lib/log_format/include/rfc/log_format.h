/* SPDX-License-Identifier: MIT */
#ifndef RFC_LOG_FORMAT_H_
#define RFC_LOG_FORMAT_H_

#include <stddef.h>
#include <stdint.h>

/*
 * Hardware-free. Record types and CRC only; the record layout arrives with
 * the logger in milestone 3. Mirrored in tools/rfc_tools/log_format.py.
 */

/** Record types. Values are stored in flight logs: do not renumber. */
enum rfc_record_type {
	RFC_REC_FLIGHT_HEADER = 0x01,
	RFC_REC_RAW_IMU = 0x02,
	RFC_REC_RAW_HIGHG = 0x03,
	RFC_REC_RAW_BARO = 0x04,
	RFC_REC_STATE_ESTIMATE = 0x05,
	RFC_REC_FLIGHT_EVENT = 0x06,
	RFC_REC_STATUS = 0x07,

	/** First and last type available to external modules. */
	RFC_REC_EXTERNAL_FIRST = 0x80,
	RFC_REC_EXTERNAL_LAST = 0xEF,

	/** Erased NOR flash reads as 0xFF, so this is never a valid type. */
	RFC_REC_ERASED = 0xFF,
};

/** CRC-16/CCITT-FALSE: polynomial 0x1021, initial value 0xFFFF. */
uint16_t rfc_log_crc16(const void *data, size_t len);

#endif /* RFC_LOG_FORMAT_H_ */

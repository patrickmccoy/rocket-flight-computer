"""Flight log record types and CRC.

Mirrors lib/log_format/include/rfc/log_format.h; the tests compare the two.
"""

import binascii
from enum import IntEnum


class RecordType(IntEnum):
    FLIGHT_HEADER = 0x01
    RAW_IMU = 0x02
    RAW_HIGHG = 0x03
    RAW_BARO = 0x04
    STATE_ESTIMATE = 0x05
    FLIGHT_EVENT = 0x06
    STATUS = 0x07
    EXTERNAL_FIRST = 0x80
    EXTERNAL_LAST = 0xEF
    ERASED = 0xFF


def crc16(data: bytes) -> int:
    """CRC-16/CCITT-FALSE: polynomial 0x1021, initial value 0xFFFF."""
    return binascii.crc_hqx(data, 0xFFFF)

import re
from pathlib import Path

from rfc_tools.log_format import RecordType, crc16

HEADER = Path(__file__).parents[2] / "lib/log_format/include/rfc/log_format.h"


def test_crc16_matches_firmware_vectors():
    # Same vectors as tests/log_format/src/main.c
    assert crc16(b"123456789") == 0x29B1
    assert crc16(b"") == 0xFFFF


def test_record_types_match_firmware_header():
    found = re.findall(r"RFC_REC_(\w+) = (0x[0-9A-Fa-f]+)", HEADER.read_text())
    assert {name: int(value, 16) for name, value in found} == {t.name: t.value for t in RecordType}

/* SPDX-License-Identifier: MIT */
#include <zephyr/ztest.h>

#include <rfc/log_format.h>

ZTEST_SUITE(log_format, NULL, NULL, NULL, NULL, NULL);

/* Same vectors as tools/tests/test_log_format.py. */
ZTEST(log_format, test_crc16_check_value)
{
	zassert_equal(rfc_log_crc16("123456789", 9), 0x29B1);
}

ZTEST(log_format, test_crc16_empty)
{
	zassert_equal(rfc_log_crc16("", 0), 0xFFFF);
}

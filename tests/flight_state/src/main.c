/* SPDX-License-Identifier: MIT */
#include <zephyr/ztest.h>

#include <rfc/flight_state.h>

ZTEST_SUITE(flight_state, NULL, NULL, NULL, NULL, NULL);

ZTEST(flight_state, test_starts_on_pad)
{
	struct rfc_flight_state fs = {.phase = RFC_PHASE_LANDED};

	rfc_flight_state_init(&fs);

	zassert_equal(fs.phase, RFC_PHASE_PAD);
}

ZTEST(flight_state, test_phase_names)
{
	zassert_str_equal(rfc_flight_phase_name(RFC_PHASE_PAD), "PAD");
	zassert_str_equal(rfc_flight_phase_name(RFC_PHASE_LANDED), "LANDED");
	zassert_str_equal(rfc_flight_phase_name((enum rfc_flight_phase)99), "UNKNOWN");
}

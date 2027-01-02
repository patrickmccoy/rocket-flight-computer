/* SPDX-License-Identifier: MIT */
#include <string.h>

#include <zephyr/ztest.h>

#include <rfc/estimator.h>

ZTEST_SUITE(estimator, NULL, NULL, NULL, NULL, NULL);

ZTEST(estimator, test_init_clears_previous_state)
{
	struct rfc_estimator est;

	memset(&est, 0xA5, sizeof(est));
	rfc_estimator_init(&est);

	zassert_equal(est.state.altitude_m, 0.0f);
	zassert_equal(est.state.velocity_mps, 0.0f);
	zassert_equal(est.state.accel_bias_mps2, 0.0f);
}

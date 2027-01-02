/* SPDX-License-Identifier: MIT */
#include <zephyr/kernel.h>

#include <rfc/channels.h>
#include <rfc/estimator.h>
#include <rfc/flight_state.h>

ZBUS_SUBSCRIBER_DEFINE(estimation_sub, 8);
ZBUS_CHAN_ADD_OBS(chan_raw_imu, estimation_sub, 0);
ZBUS_CHAN_ADD_OBS(chan_raw_highg, estimation_sub, 0);
ZBUS_CHAN_ADD_OBS(chan_raw_baro, estimation_sub, 0);

static void estimation_thread(void *p1, void *p2, void *p3)
{
	struct rfc_estimator est;
	struct rfc_flight_state fs;
	const struct zbus_channel *chan;

	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	rfc_estimator_init(&est);
	rfc_flight_state_init(&fs);

	while (zbus_sub_wait(&estimation_sub, &chan, K_FOREVER) == 0) {
		/*
		 * Milestone 4: update the estimator and flight state, then
		 * publish chan_state_estimate and chan_flight_event.
		 */
	}
}

K_THREAD_DEFINE(estimation, CONFIG_RFC_ESTIMATOR_STACK_SIZE, estimation_thread, NULL, NULL, NULL,
		CONFIG_RFC_ESTIMATOR_PRIORITY, 0, 0);

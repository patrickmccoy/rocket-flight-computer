/* SPDX-License-Identifier: MIT */
#ifndef RFC_CHANNELS_H_
#define RFC_CHANNELS_H_

#include <stdint.h>

#include <zephyr/zbus/zbus.h>

#include <rfc/estimator.h>
#include <rfc/flight_state.h>

/*
 * Public data channels. Subscribers treat them as read-only; only the owning
 * application thread publishes. Timestamps are microseconds since boot.
 */

struct rfc_raw_imu_msg {
	uint64_t timestamp_us;
	float accel_mps2[3];
	float gyro_radps[3];
};

struct rfc_raw_highg_msg {
	uint64_t timestamp_us;
	float accel_mps2[3];
};

struct rfc_raw_baro_msg {
	uint64_t timestamp_us;
	float pressure_pa;
	float temperature_c;
};

struct rfc_state_estimate_msg {
	uint64_t timestamp_us;
	struct rfc_estimate estimate;
};

/** Published once per phase transition. */
struct rfc_flight_event_msg {
	uint64_t timestamp_us;
	enum rfc_flight_phase from;
	enum rfc_flight_phase to;
};

ZBUS_CHAN_DECLARE(chan_raw_imu, chan_raw_highg, chan_raw_baro, chan_state_estimate,
		  chan_flight_event);

#endif /* RFC_CHANNELS_H_ */

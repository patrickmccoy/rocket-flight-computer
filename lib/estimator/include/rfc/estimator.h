/* SPDX-License-Identifier: MIT */
#ifndef RFC_ESTIMATOR_H_
#define RFC_ESTIMATOR_H_

/* Hardware-free: no Zephyr headers here, so it also builds on any host. */

/** Estimated vertical state, relative to the pad. */
struct rfc_estimate {
	float altitude_m;
	float velocity_mps;
	float accel_bias_mps2;
};

struct rfc_estimator {
	struct rfc_estimate state;
};

/** Reset to rest on the pad with zero bias. */
void rfc_estimator_init(struct rfc_estimator *est);

/* Milestone 4 adds the accelerometer prediction and barometer correction. */

#endif /* RFC_ESTIMATOR_H_ */

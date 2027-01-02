/* SPDX-License-Identifier: MIT */
#include <rfc/channels.h>

/* Observers attach themselves with ZBUS_CHAN_ADD_OBS() where they are defined. */

ZBUS_CHAN_DEFINE(chan_raw_imu, struct rfc_raw_imu_msg, NULL, NULL, ZBUS_OBSERVERS_EMPTY,
		 ZBUS_MSG_INIT(0));
ZBUS_CHAN_DEFINE(chan_raw_highg, struct rfc_raw_highg_msg, NULL, NULL, ZBUS_OBSERVERS_EMPTY,
		 ZBUS_MSG_INIT(0));
ZBUS_CHAN_DEFINE(chan_raw_baro, struct rfc_raw_baro_msg, NULL, NULL, ZBUS_OBSERVERS_EMPTY,
		 ZBUS_MSG_INIT(0));
ZBUS_CHAN_DEFINE(chan_state_estimate, struct rfc_state_estimate_msg, NULL, NULL,
		 ZBUS_OBSERVERS_EMPTY, ZBUS_MSG_INIT(0));
ZBUS_CHAN_DEFINE(chan_flight_event, struct rfc_flight_event_msg, NULL, NULL, ZBUS_OBSERVERS_EMPTY,
		 ZBUS_MSG_INIT(0));

/* SPDX-License-Identifier: MIT */
#include <rfc/flight_state.h>

void rfc_flight_state_init(struct rfc_flight_state *fs)
{
	fs->phase = RFC_PHASE_PAD;
}

const char *rfc_flight_phase_name(enum rfc_flight_phase phase)
{
	switch (phase) {
	case RFC_PHASE_PAD:
		return "PAD";
	case RFC_PHASE_BOOST:
		return "BOOST";
	case RFC_PHASE_COAST:
		return "COAST";
	case RFC_PHASE_APOGEE:
		return "APOGEE";
	case RFC_PHASE_DESCENT:
		return "DESCENT";
	case RFC_PHASE_LANDED:
		return "LANDED";
	}

	return "UNKNOWN";
}

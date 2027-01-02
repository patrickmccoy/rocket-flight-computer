/* SPDX-License-Identifier: MIT */
#ifndef RFC_FLIGHT_STATE_H_
#define RFC_FLIGHT_STATE_H_

/* Hardware-free. Detects and reports phases; never acts on them. */

/** Flight phases in order. Values are stored in flight logs: do not renumber. */
enum rfc_flight_phase {
	RFC_PHASE_PAD = 0,
	RFC_PHASE_BOOST = 1,
	RFC_PHASE_COAST = 2,
	RFC_PHASE_APOGEE = 3,
	RFC_PHASE_DESCENT = 4,
	RFC_PHASE_LANDED = 5,
};

struct rfc_flight_state {
	enum rfc_flight_phase phase;
};

/** Start in the PAD phase. */
void rfc_flight_state_init(struct rfc_flight_state *fs);

/** Upper-case phase name, or "UNKNOWN" for an invalid value. */
const char *rfc_flight_phase_name(enum rfc_flight_phase phase);

/* Milestone 4 adds the transition logic. */

#endif /* RFC_FLIGHT_STATE_H_ */

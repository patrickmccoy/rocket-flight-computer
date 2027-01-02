/* SPDX-License-Identifier: MIT */
#ifndef APP_SAMPLING_H_
#define APP_SAMPLING_H_

#include <stdint.h>

struct sampling_stats {
	uint32_t ticks;    /* sampling periods serviced */
	uint32_t overruns; /* periods missed because the thread ran late */
};

/** Start the fixed-rate sampling timer. */
void sampling_start(void);

struct sampling_stats sampling_get_stats(void);

#endif /* APP_SAMPLING_H_ */

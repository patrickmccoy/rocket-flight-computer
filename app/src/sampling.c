/* SPDX-License-Identifier: MIT */
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>

#include "sampling.h"

/* Otherwise the kernel silently rounds the period and the rate is wrong. */
BUILD_ASSERT(CONFIG_SYS_CLOCK_TICKS_PER_SEC % CONFIG_RFC_SAMPLE_RATE_HZ == 0,
	     "RFC_SAMPLE_RATE_HZ must divide SYS_CLOCK_TICKS_PER_SEC");

static atomic_t ticks;
static atomic_t overruns;

K_TIMER_DEFINE(sampling_timer, NULL, NULL);

void sampling_start(void)
{
	const k_timeout_t period =
		K_TICKS(CONFIG_SYS_CLOCK_TICKS_PER_SEC / CONFIG_RFC_SAMPLE_RATE_HZ);

	k_timer_start(&sampling_timer, period, period);
}

struct sampling_stats sampling_get_stats(void)
{
	return (struct sampling_stats){
		.ticks = (uint32_t)atomic_get(&ticks),
		.overruns = (uint32_t)atomic_get(&overruns),
	};
}

static void sampling_thread(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	while (true) {
		uint32_t expired = k_timer_status_sync(&sampling_timer);

		if (expired == 0) {
			/* Returns 0 at once until sampling_start() runs. */
			k_msleep(10);
			continue;
		}

		atomic_inc(&ticks);
		atomic_add(&overruns, expired - 1);

		/* Milestone 2: read the sensors and publish chan_raw_*. */
	}
}

K_THREAD_DEFINE(sampling, CONFIG_RFC_SAMPLING_STACK_SIZE, sampling_thread, NULL, NULL, NULL,
		CONFIG_RFC_SAMPLING_PRIORITY, 0, 0);

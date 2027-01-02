/* SPDX-License-Identifier: MIT */
#include <zephyr/kernel.h>

#include <rfc/channels.h>

/*
 * A zbus subscriber only learns that a channel changed, so it can miss values
 * under load. That is fine for events; milestone 3 must add a lossless queue
 * for the raw channels.
 */
ZBUS_SUBSCRIBER_DEFINE(logger_sub, 4);
ZBUS_CHAN_ADD_OBS(chan_flight_event, logger_sub, 0);

static void logger_thread(void *p1, void *p2, void *p3)
{
	const struct zbus_channel *chan;

	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	while (zbus_sub_wait(&logger_sub, &chan, K_FOREVER) == 0) {
		/* Milestone 3: encode records and write them to flash. */
	}
}

K_THREAD_DEFINE(logger, CONFIG_RFC_LOGGER_STACK_SIZE, logger_thread, NULL, NULL, NULL,
		CONFIG_RFC_LOGGER_PRIORITY, 0, 0);

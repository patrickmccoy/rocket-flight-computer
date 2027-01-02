/* SPDX-License-Identifier: MIT */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include <zephyr/app_version.h>
#include <rfc/flight_state.h>

#include "sampling.h"

int main(void)
{
	struct rfc_flight_state fs;

	rfc_flight_state_init(&fs);
	printk("rocket-flight-computer %s on %s ready, phase %s\n", APP_VERSION_EXTENDED_STRING,
	       CONFIG_BOARD_TARGET, rfc_flight_phase_name(fs.phase));

	sampling_start();

	return 0;
}

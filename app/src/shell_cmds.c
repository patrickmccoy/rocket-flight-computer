/* SPDX-License-Identifier: MIT */
#include <zephyr/drivers/flash.h>
#include <zephyr/kernel.h>
#include <zephyr/shell/shell.h>

#include <zephyr/app_version.h>

#include "sampling.h"

static int cmd_version(const struct shell *sh, size_t argc, char **argv)
{
	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	shell_print(sh, "rocket-flight-computer %s (%s)", APP_VERSION_EXTENDED_STRING,
		    CONFIG_BOARD_TARGET);
	return 0;
}

static int cmd_status(const struct shell *sh, size_t argc, char **argv)
{
	const struct sampling_stats stats = sampling_get_stats();

	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	shell_print(sh, "uptime:   %lld ms", k_uptime_get());
	shell_print(sh, "sampling: %d Hz, %u ticks, %u overruns", CONFIG_RFC_SAMPLE_RATE_HZ,
		    stats.ticks, stats.overruns);
	return 0;
}

#if DT_NODE_EXISTS(DT_NODELABEL(flight_log_flash))
static int cmd_flash(const struct shell *sh, size_t argc, char **argv)
{
	const struct device *flash = DEVICE_DT_GET(DT_NODELABEL(flight_log_flash));
	uint8_t id[3];
	int err;

	ARG_UNUSED(argc);
	ARG_UNUSED(argv);

	if (!device_is_ready(flash)) {
		shell_error(sh, "flash not detected: check the soldering (docs/hardware.md)");
		return -ENODEV;
	}

	err = flash_read_jedec_id(flash, id);
	if (err < 0) {
		shell_error(sh, "JEDEC ID read failed: %d", err);
		return err;
	}

	shell_print(sh, "flash OK, JEDEC ID %02x %02x %02x", id[0], id[1], id[2]);
	return 0;
}
#endif

SHELL_STATIC_SUBCMD_SET_CREATE(
	rfc_cmds, SHELL_CMD(version, NULL, "Firmware version and board", cmd_version),
	SHELL_CMD(status, NULL, "Uptime and sampling statistics", cmd_status),
#if DT_NODE_EXISTS(DT_NODELABEL(flight_log_flash))
	SHELL_CMD(flash, NULL, "Check the flight-log flash chip (read only)", cmd_flash),
#endif
	SHELL_SUBCMD_SET_END);

SHELL_CMD_REGISTER(rfc, &rfc_cmds, "Flight computer commands", NULL);

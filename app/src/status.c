/* SPDX-License-Identifier: MIT */
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(status, LOG_LEVEL_INF);

#define HEARTBEAT_ON_MS  50
#define HEARTBEAT_OFF_MS 950

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

static void status_thread(void *p1, void *p2, void *p3)
{
	ARG_UNUSED(p1);
	ARG_UNUSED(p2);
	ARG_UNUSED(p3);

	if (!gpio_is_ready_dt(&led) || gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE) < 0) {
		LOG_ERR("status LED unavailable");
		return;
	}

	while (true) {
		gpio_pin_set_dt(&led, 1);
		k_msleep(HEARTBEAT_ON_MS);
		gpio_pin_set_dt(&led, 0);
		k_msleep(HEARTBEAT_OFF_MS);
	}
}

K_THREAD_DEFINE(status, CONFIG_RFC_STATUS_STACK_SIZE, status_thread, NULL, NULL, NULL,
		CONFIG_RFC_STATUS_PRIORITY, 0, 0);

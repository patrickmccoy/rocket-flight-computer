/* SPDX-License-Identifier: MIT */
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

int main(void)
{
	printk("rfc hil-host ready\n");

	if (!gpio_is_ready_dt(&led) || gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE) < 0) {
		printk("status LED unavailable\n");
		return 0;
	}

	/* Milestone 5: stream flight profiles to the board under test. */
	while (true) {
		gpio_pin_toggle_dt(&led);
		k_msleep(500);
	}
}

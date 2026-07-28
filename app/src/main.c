/*
 * Copyright (c) 2016 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/usb/usb_device.h>

#include "app_version.h"

LOG_MODULE_REGISTER(app, LOG_LEVEL_INF);

/* 1000 msec = 1 sec */
#define SLEEP_TIME_MS 3000

/* The devicetree node identifier for the "led0" alias. */
#define LED0_NODE DT_ALIAS(led0)

/*
 * A build error on this line means your board is unsupported.
 * See the sample documentation for information on how to fix this.
 */
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);

int main(void) {
    bool led_state = true;

    /* 启动 USB 设备栈 */
    int ret = usb_enable(NULL);
    if (ret != 0) {
        LOG_ERR("Failed to enable USB (%d)", ret);
        return 0;
    }
    LOG_INF("USB DFU Port is ready.");
    LOG_INF("Firmware version: %s", APP_VERSION_STR);
    LOG_INF("Git commit hash:  %s", GIT_COMMIT_HASH);

    if (!gpio_is_ready_dt(&led)) {
        LOG_ERR("GPIO not ready");
        return 0;
    }

    ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
    if (ret < 0) {
        LOG_ERR("GPIO Pin configure failed (%d)", ret);
        return 0;
    }

    while (1) {
        ret = gpio_pin_toggle_dt(&led);
        if (ret < 0) {
            return 0;
        }

        led_state = !led_state;
        k_msleep(SLEEP_TIME_MS);
    }
    return 0;
}

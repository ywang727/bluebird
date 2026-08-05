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
#include "led.h"
#include "sensor_bme.h"
#include "sensor_veml.h"
#include "syscalls/kernel.h"
#include "zephyr/device.h"

LOG_MODULE_REGISTER(app, LOG_LEVEL_INF);
#define SLEEP_TIME_MS (1000)

int main(void) {
    /* 启动 USB 设备栈 */
    int ret = usb_enable(NULL);
    if (ret != 0) {
        LOG_ERR("Failed to enable USB (%d)", ret);
        return -1;
    }
    LOG_INF("USB DFU Port is ready.");
    LOG_INF("Firmware version: %s", APP_VERSION_STR);
    LOG_INF("Git commit hash:  %s", GIT_COMMIT_HASH);

    int init_top = sensor_veml_init(VEML_TOP);
    int init_bottom = sensor_veml_init(VEML_BOTTOM);

    veml6030_config_t veml_config = VEML6030_DEFAULT_CONFIG;
    veml6030_data_t data_top;
    veml6030_data_t data_bottom;

    if (init_top == 0) {
        sensor_veml_config(VEML_TOP, &veml_config);
    }
    if (init_bottom == 0) {
        sensor_veml_config(VEML_BOTTOM, &veml_config);
    }

    while (1) {
        k_msleep(SLEEP_TIME_MS);
        if (init_top == 0) {
            sensor_veml_read(VEML_TOP, &data_top);
        }
        if (init_bottom == 0) {
            sensor_veml_read(VEML_BOTTOM, &data_bottom);
        }
    }
    return 0;
}

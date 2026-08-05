#include "sensor_veml.h"

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include "bsp_veml6030.h"

LOG_MODULE_DECLARE(veml, LOG_LEVEL_INF);

const struct device* const veml_devs[VEML_NUMS] = {
    DEVICE_DT_GET(DT_NODELABEL(veml6030_top)),
    DEVICE_DT_GET(DT_NODELABEL(veml6030_buttom))};

int sensor_veml_init(veml_set_t id) {
    return bsp_veml6030_init_device(veml_devs[id]);
}

int sensor_veml_config(veml_set_t id, const veml6030_config_t* config) {
    return bsp_veml6030_config(veml_devs[id], config);
}

int sensor_veml_read(veml_set_t id, veml6030_data_t* data) {
    int ret = bsp_veml6030_read(veml_devs[id], data);
    if (ret >= 0 || ret == -E2BIG) {
        LOG_INF("[%s] Light: %d  lux, ALS raw: %d, White raw: %d %s",
                id == VEML_TOP ? "TOP" : "BOTTOM", data->light.val1,
                data->als_raw.val1, data->white_raw.val1,
                ret == -E2BIG ? "OVERFLOW" : "");
    }
    return 0;
}

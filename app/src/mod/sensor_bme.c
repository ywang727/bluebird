#include "sensor_bme.h"

#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include "bsp_bme280.h"

LOG_MODULE_DECLARE(bme, LOG_LEVEL_INF);

const struct device* const bme_dev = DEVICE_DT_GET(DT_NODELABEL(bme280));

int sensor_bme_init() { return bsp_bme280_init(bme_dev); }

int sensor_bme_read(bme280_data_t* data) {
    return bsp_bme280_read(bme_dev, data);
}

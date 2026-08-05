

#include "bsp_bme280.h"

#include <zephyr/device.h>

#include "zephyr/logging/log.h"

LOG_MODULE_REGISTER(bme, LOG_LEVEL_INF);

int bsp_bme280_init(const struct device* dev) {
    if (dev == NULL) {
        /* No such node, or the node does not have status "okay". */
        LOG_ERR("\nError: no device found.\n");
        return -EINVAL;
    }

    if (!device_is_ready(dev)) {
        LOG_ERR(
            "\nError: Device \"%s\" is not ready; "
            "check the driver initialization logs for errors.\n",
            dev->name);
        return -ENODEV;
    }

    LOG_INF("Found device \"%s\", getting sensor data\n", dev->name);
    return 0;
}

int bsp_bme280_read(const struct device* dev, bme280_data_t* data) {
    if (dev == NULL) {
        return -EINVAL;
    }

    int rc = sensor_sample_fetch(dev);
    if (rc != 0) {
        LOG_ERR("sensor_sample_fetch failed: %d", rc);
        return rc;
    }

    rc = sensor_channel_get(dev, SENSOR_CHAN_AMBIENT_TEMP, &data->temp);
    if (rc != 0) {
        LOG_ERR("sensor_channel_get(temp) failed: %d", rc);
        return rc;
    }

    rc = sensor_channel_get(dev, SENSOR_CHAN_PRESS, &data->press);
    if (rc != 0) {
        LOG_ERR("sensor_channel_get(press) failed: %d", rc);
        return rc;
    }

    rc = sensor_channel_get(dev, SENSOR_CHAN_HUMIDITY, &data->humidity);
    if (rc != 0) {
        LOG_ERR("sensor_channel_get(humidity) failed: %d", rc);
        return rc;
    }

    LOG_INF("temp: %d.%06d; press: %d.%06d; humidity: %d.%06d\n",
            data->temp.val1, data->temp.val2, data->press.val1,
            data->press.val2, data->humidity.val1, data->humidity.val2);

    return 0;
}

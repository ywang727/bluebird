#include "bsp_veml6030.h"

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/sensor/veml7700.h>
#include <zephyr/kernel.h>

#include "zephyr/logging/log.h"

LOG_MODULE_REGISTER(veml, LOG_LEVEL_INF);

int bsp_veml6030_init_device(const struct device* dev) {
    if (dev == NULL) {
        LOG_ERR("Device pointer is NULL\n");
        return -EINVAL;
    }

    if (!device_is_ready(dev)) {
        LOG_ERR("Device \"%s\" is not ready\n", dev->name);
        return -ENODEV;
    }

    LOG_INF("Device \"%s\" is ready\n", dev->name);
    return 0;
}

int bsp_veml6030_config(const struct device* dev,
                        const veml6030_config_t* config) {
    int ret;
    struct sensor_value val = {0};

    /* Set integration time */
    val.val1 = config->it;
    ret = sensor_attr_set(dev, SENSOR_CHAN_LIGHT,
                          (enum sensor_attribute)SENSOR_ATTR_VEML7700_ITIME,
                          &val);
    if (ret) {
        LOG_ERR("Failed to set itime attribute: %d", ret);
        return ret;
    }

    /* Set gain */
    val.val1 = config->gain;
    ret =
        sensor_attr_set(dev, SENSOR_CHAN_LIGHT,
                        (enum sensor_attribute)SENSOR_ATTR_VEML7700_GAIN, &val);
    if (ret) {
        LOG_ERR("Failed to set gain attribute: %d", ret);
        return ret;
    }

    LOG_INF("Configured: it=%d, gain=%d", config->it, config->gain);
    return 0;
}

int bsp_veml6030_read(const struct device* dev, veml6030_data_t* data) {
    /* Fetch sample */
    int rc = sensor_sample_fetch(dev);
    if ((rc < 0) && (rc != -E2BIG)) {
        LOG_ERR("sensor_sample_fetch failed: %d", rc);
        return rc;
    }

    /* Get light (lux) */
    rc = sensor_channel_get(dev, SENSOR_CHAN_LIGHT, &data->light);
    if (rc != 0) {
        LOG_ERR("sensor_channel_get failed: %d", rc);
        return rc;
    }
    /* Get ALS raw counts */
    rc = sensor_channel_get(
        dev, (enum sensor_channel)SENSOR_CHAN_VEML7700_RAW_COUNTS,
        &data->als_raw);
    if (rc != 0) {
        LOG_ERR("sensor_channel_get failed: %d", rc);
        return rc;
    }
    /* Get white channel raw counts */
    rc = sensor_channel_get(
        dev, (enum sensor_channel)SENSOR_CHAN_VEML7700_WHITE_RAW_COUNTS,
        &data->white_raw);
    if (rc != 0) {
        LOG_ERR("sensor_channel_get failed: %d", rc);
        return rc;
    }
    return rc;
}

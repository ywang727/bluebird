#ifndef MOD_BSP_BME200
#define MOD_BSP_BME200

#include <zephyr/drivers/sensor.h>

typedef struct _bme280_data {
    struct sensor_value temp;
    struct sensor_value press;
    struct sensor_value humidity;
} bme280_data_t;

int bsp_bme280_init(const struct device* dev);
int bsp_bme280_read(const struct device* dev, bme280_data_t* data);

#endif

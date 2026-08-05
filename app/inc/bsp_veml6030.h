#ifndef MOD_BSP_VEML6030
#define MOD_BSP_VEML6030

#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/sensor/veml7700.h>

typedef struct {
    struct sensor_value light;
    struct sensor_value als_raw;
    struct sensor_value white_raw;
} veml6030_data_t;

typedef struct {
    int it;
    int gain;
} veml6030_config_t;

int bsp_veml6030_init_device(const struct device* dev);
int bsp_veml6030_config(const struct device* dev,
                        const veml6030_config_t* config);
int bsp_veml6030_read(const struct device* dev, veml6030_data_t* data);

#endif

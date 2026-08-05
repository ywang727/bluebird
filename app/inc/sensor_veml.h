#ifndef MOD_SENSOR_VEML
#define MOD_SENSOR_VEML

#include <zephyr/drivers/sensor.h>
#include <zephyr/drivers/sensor/veml7700.h>

#include "bsp_veml6030.h"

typedef enum {
    VEML_TOP,
    VEML_BOTTOM,
    VEML_NUMS,
} veml_set_t;

#define VEML6030_DEFAULT_CONFIG      \
    {                                \
        .it = VEML7700_ALS_IT_100,   \
        .gain = VEML7700_ALS_GAIN_2, \
    }

int sensor_veml_init(veml_set_t id);
int sensor_veml_config(veml_set_t id, const veml6030_config_t* config);
int sensor_veml_read(veml_set_t id, veml6030_data_t* data);

#endif

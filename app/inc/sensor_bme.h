#ifndef MOD_SENSOR_BME
#define MOD_SENSOR_BME

#include "bsp_bme280.h"

int sensor_bme_init(void);

int sensor_bme_read(bme280_data_t* data);

#endif

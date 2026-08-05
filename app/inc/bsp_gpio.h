#ifndef MOD_BSP_GPIO
#define MOD_BSP_GPIO

#include <zephyr/drivers/gpio.h>
int bsp_gpio_init(const struct gpio_dt_spec* gpio);
int bsp_gpio_toggle(const struct gpio_dt_spec* gpio);
int bsp_gpio_set(const struct gpio_dt_spec* gpio, int val);

#endif

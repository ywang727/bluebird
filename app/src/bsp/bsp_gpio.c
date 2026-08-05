
#include "bsp_gpio.h"

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(gpio, LOG_LEVEL_INF);

int bsp_gpio_init(const struct gpio_dt_spec* gpio) {
    int ret;

    if (!gpio_is_ready_dt(gpio)) {
        LOG_ERR("gpio not ready");
        return -ENODEV;
    }

    ret = gpio_pin_configure_dt(gpio, GPIO_OUTPUT_ACTIVE);
    if (ret < 0) {
        LOG_ERR("gpio Pin configure failed (%d)", ret);
        return -EINVAL;
    }
    return 0;
}

int bsp_gpio_toggle(const struct gpio_dt_spec* gpio) {
    return gpio_pin_toggle_dt(gpio);
}

int bsp_gpio_set(const struct gpio_dt_spec* gpio, int val) {
    return gpio_pin_set_dt(gpio, val);
}

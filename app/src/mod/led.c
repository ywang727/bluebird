
#include "led.h"

#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include "bsp_gpio.h"

#define LED_ON (0)
#define LED_OFF (1)

#define LED0_NODE DT_ALIAS(led0)

LOG_MODULE_REGISTER(led, LOG_LEVEL_INF);

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED0_NODE, gpios);

int led_init(void) { return bsp_gpio_init(&led); }

int led_toggle(void) { return bsp_gpio_toggle(&led); }

int led_on(void) { return bsp_gpio_set(&led, LED_ON); }

int led_off(void) { return bsp_gpio_set(&led, LED_OFF); }

# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(bluebird)

# Include the Git versioning and header generation script
include(git_version.cmake)

target_sources(app PRIVATE
    src/main.c
    src/shell/fwinfo.c
    src/bsp/bsp_gpio.c
    src/bsp/bsp_bme280.c
    src/bsp/bsp_veml6030.c
    src/mod/led.c
    src/mod/sensor_bme.c
    src/mod/sensor_veml.c
)

 target_include_directories(app PRIVATE inc)

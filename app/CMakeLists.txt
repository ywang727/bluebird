# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(blinky)

# Include the Git versioning and header generation script
include(git_version.cmake)

target_sources(app PRIVATE 
    src/main.c 
    src/shell/fwinfo.c
)

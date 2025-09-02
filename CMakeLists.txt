# SPDX-License-Identifier: Apache-2.0

cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(valve_control)

target_sources(app PRIVATE 
    src/main.c
    src/valve_control.c
    src/valve_hw.c
)

# Check if we're using fake hardware configuration
if(DEFINED EXTRA_CONF_FILE AND EXTRA_CONF_FILE MATCHES "prj_fake.conf")
    target_compile_definitions(app PRIVATE VALVE_FAKE_HW=1)
endif()

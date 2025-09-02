/*
 * Copyright (c) 2024
 * Valve Control Logic
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef VALVE_CONTROL_H
#define VALVE_CONTROL_H

#include <zephyr/kernel.h>

/*===========================================================================
 * VALVE CONTROL INTERFACE
 *===========================================================================*/

/**
 * @brief Initialize valve control system
 * @return 0 on success, negative error code on failure
 */
int valve_control_init(void);

/**
 * @brief Open the valve by running motor in forward direction
 * @return 0 on success, negative error code on failure
 */
int valve_open(void);

/**
 * @brief Close the valve by running motor in reverse direction
 * @return 0 on success, negative error code on failure
 */
int valve_close(void);

/**
 * @brief Execute one complete valve control cycle
 * Opens valve, holds for 5 seconds, then closes valve
 */
void valve_control_cycle(void);

/**
 * @brief Sleep wrapper function for testing
 * @param ms Milliseconds to sleep
 */
void valve_sleep_ms(int32_t ms);

#endif /* VALVE_CONTROL_H */

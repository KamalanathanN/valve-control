/*
 * Copyright (c) 2024
 * Valve Hardware Abstraction Layer
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef VALVE_HW_H
#define VALVE_HW_H

#include <zephyr/kernel.h>

/*===========================================================================
 * HARDWARE ABSTRACTION LAYER INTERFACE
 *===========================================================================*/

/**
 * @brief Initialize valve hardware
 * @return 0 on success, negative error code on failure
 */
int valve_hw_init(void);

/**
 * @brief Set H-bridge control signals for opening valve
 * Sets IN1=HIGH, IN2=LOW for forward motor direction
 */
void valve_hw_set_open_signals(void);

/**
 * @brief Set H-bridge control signals for closing valve
 * Sets IN1=LOW, IN2=HIGH for reverse motor direction
 */
void valve_hw_set_close_signals(void);

/**
 * @brief Stop valve motor by setting both control signals low
 * Sets IN1=LOW, IN2=LOW to stop motor
 */
void valve_hw_stop_motor(void);

/**
 * @brief Set LED state for status indication
 * @param state 1 to turn LED on, 0 to turn LED off
 */
void valve_hw_set_led(int state);

#endif /* VALVE_HW_H */

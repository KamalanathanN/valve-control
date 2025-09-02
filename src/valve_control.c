/*
 * Copyright (c) 2024
 * Valve Control Logic Implementation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "valve_control.h"
#include "valve_hw.h"
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

/*===========================================================================
 * CONSTANTS
 *===========================================================================*/

/* Valve operation timing constants */
#define VALVE_OPEN_DURATION_MS      5000    /* Time to keep valve open */
#define VALVE_MOTOR_RUN_TIME_MS     14000   /* Motor run time for full operation */

/*===========================================================================
 * PRIVATE FUNCTIONS
 *===========================================================================*/

/* Sleep wrapper function - can be mocked in tests */
#ifndef VALVE_UNIT_TESTS
void valve_sleep_ms(int32_t ms)
{
    k_msleep(ms);
}
#endif

/*===========================================================================
 * PUBLIC FUNCTIONS
 *===========================================================================*/

int valve_control_init(void)
{
    int ret;
    
    /* Initialize hardware abstraction layer */
    ret = valve_hw_init();
    if (ret < 0) {
        printk("ERROR: Valve hardware initialization failed: %d\n", ret);
        return ret;
    }
    
    /* Ensure motor is stopped initially */
    valve_hw_stop_motor();
    
    printk("Valve control system initialized successfully\n");
    return 0;
}

int valve_open(void)
{
    printk("Opening valve...\n");
    
    /* Turn off LED to indicate motor operation */
    valve_hw_set_led(0);
    
    /* Set H-bridge signals for opening valve */
    valve_hw_set_open_signals();
    
    /* Run motor for specified duration to ensure full open */
    valve_sleep_ms(VALVE_MOTOR_RUN_TIME_MS);
    
    /* Stop motor */
    valve_hw_stop_motor();
    
    /* Turn on LED to indicate valve is open */
    valve_hw_set_led(1);
    
    printk("Valve is now OPEN\n");
    return 0;
}

int valve_close(void)
{
    printk("Closing valve...\n");
    
    /* Turn off LED to indicate motor operation */
    valve_hw_set_led(0);
    
    /* Set H-bridge signals for closing valve */
    valve_hw_set_close_signals();
    
    /* Run motor for specified duration to ensure full close */
    valve_sleep_ms(VALVE_MOTOR_RUN_TIME_MS);
    
    /* Stop motor */
    valve_hw_stop_motor();
    
    /* Turn on LED to indicate valve is closed */
    valve_hw_set_led(1);
    
    printk("Valve is now CLOSED\n");
    return 0;
}

void valve_control_cycle(void)
{
    /* Step 1: Open the valve */
    valve_open();
    
    /* Step 2: Keep valve open for exactly 5 seconds as required */
    printk("Holding valve open for %d seconds...\n", VALVE_OPEN_DURATION_MS / 1000);
    valve_sleep_ms(VALVE_OPEN_DURATION_MS);
    
    /* Step 3: Close the valve */
    valve_close();
    
    printk("Valve control cycle completed\n");
}

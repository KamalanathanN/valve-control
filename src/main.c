/*
 * Copyright (c) 2024
 * Valve Control System - Zephyr RTOS Application
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include "valve_control.h"

/*===========================================================================
 * CONSTANTS
 *===========================================================================*/

#define CYCLE_WAIT_TIME_MS          2000    /* Wait time between cycles */

/*===========================================================================
 * PUBLIC FUNCTIONS
 *===========================================================================*/

/**
 * @brief Main application entry point
 * @return 0 on success, negative error code on failure
 */
int main(void)
{
    int ret;
    
    printk("=== Zephyr Valve Control System ===\n");
    printk("Initializing...\n");

    /* Initialize valve control system */
    ret = valve_control_init();
    if (ret < 0) {
        printk("FATAL: Valve control initialization failed: %d\n", ret);
        return ret;
    }
    
    printk("Initialization complete. Starting valve control cycles.\n");
    printk("Cycle: Open -> Hold 5s -> Close -> Wait 2s -> Repeat\n");
 
    /* Main control loop */
    while (1) {
        /* Execute one complete valve control cycle */
        valve_control_cycle();
        
        /* Wait before starting next cycle */
        printk("Waiting %d seconds before next cycle...\n", CYCLE_WAIT_TIME_MS / 1000);
        k_msleep(CYCLE_WAIT_TIME_MS);
        printk("--- Starting new cycle ---\n");
    }
    
    return 0;
}
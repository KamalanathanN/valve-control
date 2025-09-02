/*
 * Copyright (c) 2024
 * Valve Hardware Abstraction Layer Implementation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "valve_hw.h"
#include <zephyr/sys/printk.h>

#ifdef VALVE_FAKE_HW
/*===========================================================================
 * FAKE HARDWARE IMPLEMENTATION
 *===========================================================================*/

int valve_hw_init(void)
{
    printk("[FAKE] Valve hardware initialized\n");
    return 0;
}

void valve_hw_set_open_signals(void)
{
    printk("[FAKE] H-bridge signals: IN1=HIGH, IN2=LOW (open valve)\n");
}

void valve_hw_set_close_signals(void)
{
    printk("[FAKE] H-bridge signals: IN1=LOW, IN2=HIGH (close valve)\n");
}

void valve_hw_stop_motor(void)
{
    printk("[FAKE] H-bridge signals: IN1=LOW, IN2=LOW (stop motor)\n");
}

void valve_hw_set_led(int state)
{
    printk("[FAKE] LED state: %s\n", state ? "ON" : "OFF");
}

#else
/*===========================================================================
 * REAL HARDWARE IMPLEMENTATION
 *===========================================================================*/

#include <zephyr/drivers/gpio.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>

/* GPIO pin assignments for L298N motor driver */
#define VALVE_IN1_PIN               4
#define VALVE_IN2_PIN               5

/* GPIO device and pin specifications */
static const struct device *gpio_dev;
static struct gpio_dt_spec valve_in1_spec;
static struct gpio_dt_spec valve_in2_spec;
static struct gpio_dt_spec led_spec;

int valve_hw_init(void)
{
    int ret;
    
    /* Get GPIO device - using gpio4 for Teensy pins 2 and 3 */
    gpio_dev = DEVICE_DT_GET(DT_NODELABEL(gpio4));
    if (!device_is_ready(gpio_dev)) {
        printk("ERROR: GPIO device not ready\n");
        return -ENODEV;
    }

    /* Initialize valve control pin specifications */
    valve_in1_spec.port = gpio_dev;
    valve_in1_spec.pin = VALVE_IN1_PIN;
    valve_in1_spec.dt_flags = GPIO_ACTIVE_HIGH;

    valve_in2_spec.port = gpio_dev;
    valve_in2_spec.pin = VALVE_IN2_PIN;
    valve_in2_spec.dt_flags = GPIO_ACTIVE_HIGH;

    /* Configure valve control pins as outputs (initially inactive) */
    ret = gpio_pin_configure_dt(&valve_in1_spec, GPIO_OUTPUT_INACTIVE);
    if (ret < 0) {
        printk("ERROR: Failed to configure valve IN1 pin: %d\n", ret);
        return ret;
    }

    ret = gpio_pin_configure_dt(&valve_in2_spec, GPIO_OUTPUT_INACTIVE);
    if (ret < 0) {
        printk("ERROR: Failed to configure valve IN2 pin: %d\n", ret);
        return ret;
    }

    /* Initialize built-in LED if available */
    if (DT_NODE_HAS_STATUS(DT_ALIAS(led0), okay)) {
        led_spec = (struct gpio_dt_spec)GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
        if (gpio_is_ready_dt(&led_spec)) {
            ret = gpio_pin_configure_dt(&led_spec, GPIO_OUTPUT_ACTIVE);
            if (ret < 0) {
                printk("WARNING: Failed to configure LED pin: %d\n", ret);
            } else {
                gpio_pin_set_dt(&led_spec, 1); /* Turn LED on initially */
                printk("Status LED initialized successfully\n");
            }
        }
    }

    printk("Valve GPIO pins initialized successfully\n");
    return 0;
}

void valve_hw_set_open_signals(void)
{
    /* Set motor direction for opening (IN1=HIGH, IN2=LOW) */
    gpio_pin_set_dt(&valve_in1_spec, 1);
    gpio_pin_set_dt(&valve_in2_spec, 0);
}

void valve_hw_set_close_signals(void)
{
    /* Set motor direction for closing (IN1=LOW, IN2=HIGH) */
    gpio_pin_set_dt(&valve_in1_spec, 0);
    gpio_pin_set_dt(&valve_in2_spec, 1);
}

void valve_hw_stop_motor(void)
{
    /* Stop motor by setting both control pins low */
    gpio_pin_set_dt(&valve_in1_spec, 0);
    gpio_pin_set_dt(&valve_in2_spec, 0);
}

void valve_hw_set_led(int state)
{
    if (gpio_is_ready_dt(&led_spec)) {
        gpio_pin_set_dt(&led_spec, state);
    }
}

#endif /* VALVE_FAKE_HW */

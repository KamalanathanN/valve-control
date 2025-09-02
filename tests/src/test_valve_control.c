/*
 * Copyright (c) 2024
 * Valve Control Unit Tests using FFF
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/ztest.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

/* Include FFF framework */
#include "fff.h"

/* Include modules under test */
#include "valve_control.h"
#include "valve_hw.h"

/* Define FFF globals */
DEFINE_FFF_GLOBALS;

/* Mock function declarations for valve hardware */
FAKE_VOID_FUNC(valve_hw_set_open_signals);
FAKE_VOID_FUNC(valve_hw_set_close_signals);
FAKE_VOID_FUNC(valve_hw_stop_motor);
FAKE_VOID_FUNC(valve_hw_set_led, int);
FAKE_VALUE_FUNC(int, valve_hw_init);

/* Mock valve_sleep_ms to avoid actual delays in tests */
FAKE_VOID_FUNC(valve_sleep_ms, int32_t);

/* Test setup and teardown */
static void test_setup(void *fixture)
{
    /* Reset all fakes before each test */
    RESET_FAKE(valve_hw_set_open_signals);
    RESET_FAKE(valve_hw_set_close_signals);
    RESET_FAKE(valve_hw_stop_motor);
    RESET_FAKE(valve_hw_set_led);
    RESET_FAKE(valve_hw_init);
    RESET_FAKE(valve_sleep_ms);
    
    /* Reset FFF internal counters */
    FFF_RESET_HISTORY();
}

/*===========================================================================
 * VALVE CONTROL INITIALIZATION TESTS
 *===========================================================================*/

ZTEST(valve_control_tests, test_valve_control_init_success)
{
    /* Arrange */
    valve_hw_init_fake.return_val = 0;
    
    /* Act */
    int result = valve_control_init();
    
    /* Assert */
    zassert_equal(result, 0, "valve_control_init should return 0 on success");
    zassert_equal(valve_hw_init_fake.call_count, 1, "valve_hw_init should be called once");
    zassert_equal(valve_hw_stop_motor_fake.call_count, 1, "valve_hw_stop_motor should be called once");
}

ZTEST(valve_control_tests, test_valve_control_init_hw_failure)
{
    /* Arrange */
    valve_hw_init_fake.return_val = -1;
    
    /* Act */
    int result = valve_control_init();
    
    /* Assert */
    zassert_equal(result, -1, "valve_control_init should return error code from hw init");
    zassert_equal(valve_hw_init_fake.call_count, 1, "valve_hw_init should be called once");
    zassert_equal(valve_hw_stop_motor_fake.call_count, 0, "valve_hw_stop_motor should not be called on hw init failure");
}

/*===========================================================================
 * VALVE OPEN TESTS
 *===========================================================================*/

ZTEST(valve_control_tests, test_valve_open_correct_sequence)
{
    /* Act */
    int result = valve_open();
    
    /* Assert */
    zassert_equal(result, 0, "valve_open should return 0 on success");
    
    /* Verify correct H-bridge signal sequence */
    zassert_equal(valve_hw_set_led_fake.call_count, 2, "LED should be set twice (off, then on)");
    zassert_equal(valve_hw_set_led_fake.arg0_history[0], 0, "First LED call should turn LED off");
    zassert_equal(valve_hw_set_led_fake.arg0_history[1], 1, "Second LED call should turn LED on");
    
    zassert_equal(valve_hw_set_open_signals_fake.call_count, 1, "Open signals should be set once");
    zassert_equal(valve_hw_stop_motor_fake.call_count, 1, "Motor should be stopped once");
    zassert_equal(valve_sleep_ms_fake.call_count, 1, "Should sleep once for motor run time");
    zassert_equal(valve_sleep_ms_fake.arg0_history[0], 14000, "Should sleep for 14 seconds");
}

ZTEST(valve_control_tests, test_valve_open_call_order)
{
    /* Act */
    valve_open();
    
    /* Assert correct call order using FFF history */
    zassert_equal(fff.call_history[0], (void*)valve_hw_set_led, "First call should be LED off");
    zassert_equal(fff.call_history[1], (void*)valve_hw_set_open_signals, "Second call should be open signals");
    zassert_equal(fff.call_history[2], (void*)valve_sleep_ms, "Third call should be sleep");
    zassert_equal(fff.call_history[3], (void*)valve_hw_stop_motor, "Fourth call should be stop motor");
    zassert_equal(fff.call_history[4], (void*)valve_hw_set_led, "Fifth call should be LED on");
}

/*===========================================================================
 * VALVE CLOSE TESTS
 *===========================================================================*/

ZTEST(valve_control_tests, test_valve_close_correct_sequence)
{
    /* Act */
    int result = valve_close();
    
    /* Assert */
    zassert_equal(result, 0, "valve_close should return 0 on success");
    
    /* Verify correct H-bridge signal sequence */
    zassert_equal(valve_hw_set_led_fake.call_count, 2, "LED should be set twice (off, then on)");
    zassert_equal(valve_hw_set_led_fake.arg0_history[0], 0, "First LED call should turn LED off");
    zassert_equal(valve_hw_set_led_fake.arg0_history[1], 1, "Second LED call should turn LED on");
    
    zassert_equal(valve_hw_set_close_signals_fake.call_count, 1, "Close signals should be set once");
    zassert_equal(valve_hw_stop_motor_fake.call_count, 1, "Motor should be stopped once");
    zassert_equal(valve_sleep_ms_fake.call_count, 1, "Should sleep once for motor run time");
    zassert_equal(valve_sleep_ms_fake.arg0_history[0], 14000, "Should sleep for 14 seconds");
}

ZTEST(valve_control_tests, test_valve_close_call_order)
{
    /* Act */
    valve_close();
    
    /* Assert correct call order using FFF history */
    zassert_equal(fff.call_history[0], (void*)valve_hw_set_led, "First call should be LED off");
    zassert_equal(fff.call_history[1], (void*)valve_hw_set_close_signals, "Second call should be close signals");
    zassert_equal(fff.call_history[2], (void*)valve_sleep_ms, "Third call should be sleep");
    zassert_equal(fff.call_history[3], (void*)valve_hw_stop_motor, "Fourth call should be stop motor");
    zassert_equal(fff.call_history[4], (void*)valve_hw_set_led, "Fifth call should be LED on");
}

/*===========================================================================
 * VALVE CONTROL CYCLE TESTS
 *===========================================================================*/

ZTEST(valve_control_tests, test_valve_control_cycle_sequence)
{
    /* Act */
    valve_control_cycle();
    
    /* Assert */
    /* Should have called open signals once and close signals once */
    zassert_equal(valve_hw_set_open_signals_fake.call_count, 1, "Open signals should be called once");
    zassert_equal(valve_hw_set_close_signals_fake.call_count, 1, "Close signals should be called once");
    
    /* Should have stopped motor twice (once for open, once for close) */
    zassert_equal(valve_hw_stop_motor_fake.call_count, 2, "Motor should be stopped twice");
    
    /* Should have set LED 4 times (off/on for open, off/on for close) */
    zassert_equal(valve_hw_set_led_fake.call_count, 4, "LED should be set 4 times");
    
    /* Should have slept 3 times: motor run (open), hold open, motor run (close) */
    zassert_equal(valve_sleep_ms_fake.call_count, 3, "Should sleep 3 times");
    zassert_equal(valve_sleep_ms_fake.arg0_history[0], 14000, "First sleep: motor run time");
    zassert_equal(valve_sleep_ms_fake.arg0_history[1], 5000, "Second sleep: hold open time");
    zassert_equal(valve_sleep_ms_fake.arg0_history[2], 14000, "Third sleep: motor run time");
}

/*===========================================================================
 * H-BRIDGE SIGNAL MAPPING TESTS
 *===========================================================================*/

ZTEST(valve_control_tests, test_hbridge_signal_mapping_open_vs_close)
{
    /* Test that open and close use different H-bridge signals */
    
    /* Act - Open valve */
    valve_open();
    int open_signals_count = valve_hw_set_open_signals_fake.call_count;
    int close_signals_count = valve_hw_set_close_signals_fake.call_count;
    
    /* Reset and test close */
    RESET_FAKE(valve_hw_set_open_signals);
    RESET_FAKE(valve_hw_set_close_signals);
    
    /* Act - Close valve */
    valve_close();
    
    /* Assert */
    zassert_equal(open_signals_count, 1, "Open should call set_open_signals");
    zassert_equal(close_signals_count, 0, "Open should not call set_close_signals");
    zassert_equal(valve_hw_set_open_signals_fake.call_count, 0, "Close should not call set_open_signals");
    zassert_equal(valve_hw_set_close_signals_fake.call_count, 1, "Close should call set_close_signals");
}

/*===========================================================================
 * TEST SUITE SETUP
 *===========================================================================*/

ZTEST_SUITE(valve_control_tests, NULL, NULL, test_setup, NULL, NULL);

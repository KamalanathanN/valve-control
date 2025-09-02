.. zephyr:code-sample:: valve_control
   :name: U.S. Solid Motorized Ball Valve Control
   :relevant-api: gpio_interface

   Control a U.S. Solid 1" Motorized Ball Valve using L298N H-Bridge and Teensy 4.1

Overview
********

This project demonstrates how to control a U.S. Solid 1" Motorized Stainless Steel Ball Valve
using a Teensy 4.1 microcontroller and an L298N H-Bridge motor driver. The valve operates on
9-24V DC with a 5-wire setup and includes indicator lights for open/closed positions.

The project performs continuous cycles of:

1. Opening the valve (14-second motor run time)
2. Holding open for 5 seconds
3. Closing the valve (14-second motor run time)
4. Waiting 2 seconds before repeating

Hardware Requirements
*********************

* Teensy 4.1 Development Board
* U.S. Solid 1" Motorized Stainless Steel Ball Valve (9-24V DC, 5-Wire Setup)
* L298N H-Bridge Motor Driver Module
* 9-24V DC Power Supply (for valve motor)
* Jumper wires for connections

Wiring Diagram
**************

Connect the components as follows:

.. list-table:: L298N to Teensy 4.1 Connections
   :header-rows: 1

   * - L298N Pin
     - Teensy 4.1 Pin
     - Purpose
   * - +12V / VMS
     - External 9-24V DC (+)
     - Powers the valve's motor
   * - GND
     - GND + External 9-24V DC (-)
     - Common ground reference
   * - 5V / VCC
     - VUSB (5V)
     - Powers L298N logic circuits
   * - IN1
     - Digital Pin 2
     - Motor direction control 1
   * - IN2
     - Digital Pin 3
     - Motor direction control 2
   * - OUT1
     - Valve Yellow Wire
     - Motor output terminal 1
   * - OUT2
     - Valve Blue Wire
     - Motor output terminal 2

.. list-table:: Valve Wire Colors and Connections
   :header-rows: 1

   * - Wire Color
     - Connection
     - Purpose
   * - Red
     - +9-24V DC Power Supply
     - Motor power positive
   * - Black
     - Ground / Power Supply (-)
     - Motor power negative
   * - Yellow
     - L298N OUT1
     - Motor terminal 1
   * - Blue
     - L298N OUT2
     - Motor terminal 2
   * - Green
     - Position feedback (optional)
     - Valve position indicator

Safety Considerations
*********************

* **Power Supply**: Use an appropriate 9-24V DC power supply rated for the valve's current draw
* **Wiring**: Ensure all connections are secure and properly insulated
* **Motor Direction**: The valve has internal limit switches that prevent over-rotation
* **Emergency Stop**: Consider implementing emergency stop functionality for safety

Building and Running
********************

This is a standalone Zephyr project. To build and run:

1. Clone this repository:

.. code-block:: console

   $ git clone https://github.com/KamalanathanN/valve-control/ valve-control 
   $ cd valve-control

2. **Prerequisites: Set up Zephyr Development Environment**

Before proceeding, ensure you have a complete Zephyr development environment set up. 
Follow the official `Zephyr Getting Started Guide <https://docs.zephyrproject.org/latest/develop/getting_started/index.html>`_ 
to install all required dependencies:

* Install system dependencies (CMake, Python 3.10+, Device Tree Compiler, etc.)
* Set up Python virtual environment
* Install west meta-tool
* Install Zephyr SDK

**Quick verification** - these commands should work without errors:

.. code-block:: console

   $ cmake --version    # Should be 3.20.5+
   $ python3 --version  # Should be 3.10+
   $ dtc --version      # Should be 1.4.6+
   $ west --version     # Should show west version

If any of these fail, complete the Zephyr Getting Started Guide setup first.

3. Initialize the west workspace:

**Important**: Ensure your Python virtual environment is activated before running any west commands. 
If you followed the Zephyr Getting Started Guide, activate it with:

.. code-block:: console

   $ source ~/zephyrproject/.venv/bin/activate  # Linux/macOS
   # or on Windows: zephyrproject\.venv\Scripts\activate.bat

Then initialize the workspace:

.. code-block:: console

   $ west init -l .
   $ west update

**Note**: All subsequent west commands (build, flash, etc.) should also be run within this activated virtual environment.

4. Build and flash to Teensy 4.1:

**Option A: Real Hardware Mode (Default)**

.. code-block:: console

   $ west build -b teensy41 -S cdc-acm-console
   $ west flash

**Option B: Fake Hardware Mode (No valve connected)**

.. code-block:: console

   $ west build -b teensy41 -S cdc-acm-console -- -DEXTRA_CONF_FILE=prj_fake.conf
   $ west flash

**Option C: Using UART Console (Pins 0/1)**

.. code-block:: console

   $ west build -b teensy41
   $ west flash

Unit Testing
************

This project includes comprehensive unit tests using the Fake Function Framework (FFF):

.. code-block:: console

   $ cd tests
   $ west build -b native_sim
   $ west build -t run

Console Configuration
**********************

This project supports two console output methods:

**USB Console (Default with cdc-acm-console snippet)**

After flashing with the ``-S cdc-acm-console`` option, the Teensy 4.1 will appear as a USB serial device on your host computer. No additional hardware is required.

* Connect via USB cable
* Look for a device like ``/dev/ttyACM0`` (Linux) or ``tty.usbmodem14203`` (macOS)
* Use any serial monitor (screen, minicom, or IDE serial monitor)

.. code-block:: console

   $ screen /dev/ttyACM0 115200

**UART Console (Physical pins 0 and 1)**

By default, console output maps to Teensy pins 0 (RX1) and 1 (TX1). Connect a USB-to-serial adapter to use this option.

* Pin 0: UART RX (connect to adapter TX)
* Pin 1: UART TX (connect to adapter RX)
* Settings: 115200 baud, 8 data bits, no parity, 1 stop bit

.. code-block:: console

   $ screen /dev/ttyUSB0 115200

Sample Output
*************

.. code-block:: console

   Valve controller initialized. Starting cycle.
   Opening valve...
   Valve is now OPEN.
   Holding open for 5 seconds...
   Closing valve...
   Valve is now CLOSED.
   Cycle complete. Waiting for 2 seconds before starting over.
   Opening valve...
   Valve is now OPEN.
   Holding open for 5 seconds...
   Closing valve...
   Valve is now CLOSED.
   Cycle complete. Waiting for 2 seconds before starting over.

Features
********

* **Automated Valve Control**: Continuous open/close cycles with configurable timing
* **Motor Direction Control**: Uses H-Bridge for bidirectional motor control
* **Status Indication**: Built-in LED indicates motor status (ON = idle, OFF = running)
* **Serial Logging**: Detailed status messages via UART console
* **Safety Timing**: 14-second maximum motor run time to prevent damage
* **Hardware Abstraction**: Build-time toggle between real and fake hardware implementations
* **Unit Testing**: Comprehensive test suite using Fake Function Framework (FFF)

Project Structure
*****************

This standalone Zephyr project includes:

* **src/main.c**: Main application entry point
* **src/valve_control.c/h**: High-level valve control logic
* **src/valve_hw.c/h**: Hardware abstraction layer with real/fake implementations
* **tests/**: Unit test suite with FFF framework
* **prj.conf**: Default project configuration
* **prj_fake.conf**: Configuration for fake hardware mode
* **Kconfig**: Build-time configuration options
* **boards/teensy41.overlay**: Device tree overlay for GPIO pin configuration
* **CMakeLists.txt**: Build configuration
* **west.yml**: West workspace manifest for dependency management

Customization
*************

You can modify the following parameters in ``src/main.c``:

* ``OPEN_DURATION_MS``: Time to keep valve open (default: 5000ms)
* ``MOTOR_RUN_TIME_MS``: Maximum motor run time (default: 14000ms)
* ``VALVE_IN1_PIN`` / ``VALVE_IN2_PIN``: GPIO pins for motor control (mapped to GPIO4_4 and GPIO4_5)

Troubleshooting
***************

* **Valve doesn't move**: Check power supply voltage and connections
* **Motor runs continuously**: Verify limit switch functionality and reduce ``MOTOR_RUN_TIME_MS``
* **No serial output**: For USB console, ensure USB cable is connected and check for CDC-ACM device. For UART console, verify USB-to-serial adapter connections and baud rate (115200)
* **LED not working**: LED functionality is optional and won't affect valve operation

References
**********

* `L298N H-Bridge Motor Driver Datasheet <https://www.st.com/resource/en/datasheet/l298.pdf>`_
* `Teensy 4.1 Pinout Reference <https://www.pjrc.com/store/teensy41.html>`_
* `Zephyr GPIO Driver API <https://docs.zephyrproject.org/latest/hardware/peripherals/gpio.html>`_
* `Zephyr Teensy 4.1 Console Configuration <https://docs.zephyrproject.org/latest/boards/pjrc/teensy4/doc/index.html#configuring-a-console>`_

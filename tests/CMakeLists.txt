# Unit Tests CMakeLists.txt

cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(valve_control_tests)

# Add FFF framework
target_include_directories(app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/fff)

# Add source files under test
target_sources(app PRIVATE 
    ../src/valve_control.c
    src/test_valve_control.c
)

# Add include directories
target_include_directories(app PRIVATE ../src)

# Define that we're in unit test mode and use fake hardware
target_compile_definitions(app PRIVATE VALVE_FAKE_HW=1 VALVE_UNIT_TESTS=1)

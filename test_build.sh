#!/bin/bash
# Test script for valve control project

echo "=== Valve Control Build Test Script ==="

# Test 1: Build with real hardware (default)
echo "Testing real hardware build..."
if west build -b teensy41 --pristine; then
    echo "✓ Real hardware build successful"
else
    echo "✗ Real hardware build failed"
    exit 1
fi

# Test 2: Build with fake hardware
echo "Testing fake hardware build..."
if west build -b teensy41 --pristine -- -DEXTRA_CONF_FILE=prj_fake.conf; then
    echo "✓ Fake hardware build successful"
else
    echo "✗ Fake hardware build failed"
    exit 1
fi

# Test 3: Build unit tests
echo "Testing unit tests build..."
cd tests
if west build -b native_sim --pristine; then
    echo "✓ Unit tests build successful"
    
    # Run unit tests
    echo "Running unit tests..."
    if west build -t run; then
        echo "✓ Unit tests passed"
    else
        echo "✗ Unit tests failed"
        exit 1
    fi
else
    echo "✗ Unit tests build failed"
    exit 1
fi

echo "=== All tests passed! ==="

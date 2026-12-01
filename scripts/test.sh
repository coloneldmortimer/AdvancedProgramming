#!/bin/bash

mkdir -p build/tests
c++ -std=c++11 -O2 -Wall -Wextra -pedantic -Iinclude \
    tests/CH1_tests.cpp src/physical_grid.cpp src/jacobi.cpp src/source.cpp \
    -o build/tests/CH1_tests
./build/tests/CH1_tests
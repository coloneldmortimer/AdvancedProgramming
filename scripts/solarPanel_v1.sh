#!/bin/bash

mkdir -p build
c++ -O2 -Wall -Wextra -pedantic src/*.cpp -Iinclude -o build/solarPanel_v1
./build/solarPanel_v1 1e-10 100000
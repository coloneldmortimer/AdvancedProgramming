#!/bin/bash

mkdir -p build
c++ -std=c++11 -O2 -Wall -Wextra -pedantic src/*.cpp -Iinclude -o build/solarPanel
./build/solarPanel_v1 1e-10 100000
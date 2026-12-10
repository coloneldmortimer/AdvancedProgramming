#!/bin/bash

mkdir -p build
cmake -S . -B build                                                                 
cmake --build build

./build/solar_panel
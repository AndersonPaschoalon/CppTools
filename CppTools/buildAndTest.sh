#!/bin/bash
# Builds the library and runs all unit tests with CMake/CTest.
set -e
cd "$(dirname "$0")"
cmake -S . -B build
cmake --build build -j
ctest --test-dir build --output-on-failure

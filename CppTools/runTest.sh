#!/bin/bash
# Builds the library and runs all unit tests (see "make test").
cd "$(dirname "$0")" && make test

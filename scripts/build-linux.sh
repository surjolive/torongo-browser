#!/usr/bin/env sh
set -eu

cmake --preset linux
cmake --build --preset linux
ctest --test-dir build/linux --output-on-failure

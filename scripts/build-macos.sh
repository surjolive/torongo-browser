#!/usr/bin/env sh
set -eu

cmake --preset macos
cmake --build --preset macos
ctest --test-dir build/macos --output-on-failure

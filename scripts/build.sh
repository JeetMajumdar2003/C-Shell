#!/usr/bin/env sh
set -eu

# Out-of-source build
cmake --preset default
cmake --build --preset default

#!/usr/bin/env sh
set -eu

cmake --preset default
cmake --build --preset default
ctest --preset default

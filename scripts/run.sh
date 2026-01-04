#!/usr/bin/env sh
set -eu

cmake --preset default >/dev/null
cmake --build --preset default >/dev/null

exec "$(dirname "$0")/../build/c-shell" "$@"

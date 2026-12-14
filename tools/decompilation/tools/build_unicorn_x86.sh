#!/bin/sh
# Use the user's extracted Unicorn source. No network or package installation.
set -eu
src=$(cd "$1" && pwd)
build=${2:-$src/build-hybrid-x86}
cmake -S "$src" -B "$build" -G Ninja -DUNICORN_ARCH=x86 -DUNICORN_BUILD_TESTS=OFF -DUNICORN_INSTALL=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build "$build" --parallel "${JOBS:-4}"
printf '\nSet PYTHONPATH to %s/bindings/python and LIBUNICORN_PATH to %s.\n' "$src" "$build"

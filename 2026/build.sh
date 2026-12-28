#!/bin/bash
set -e

GENERATOR="-G Ninja"

# Run with --fresh when root CML is modified
if [ $# -gt 0 ]; then
    if [ $1 == '--fresh' ]; then
        cmake --fresh -S . -B build $GENERATOR
    fi
fi

cmake --build build --parallel

ctest --test-dir build --output-on-failure

#################################################################################
#   For days 1-7:
#
#   Ninja:
#       Gen:   1.328s
#       Build: 0.308s
#
#   Make:
#       Gen:   1.704s
#       Build: 0.486s

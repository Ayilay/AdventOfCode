#!/bin/bash
set -e

# Run with --fresh when root CML is modified
if [ $# -gt 0 ]; then
    if [ $1 == '--fresh' ]; then
        cmake --fresh -S . -B build
    fi
fi

cmake --build build --parallel

ctest --build-dir build --test-dir build --output-on-failure


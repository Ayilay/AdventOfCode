#!/bin/bash
set -e

#cmake --fresh -S . -B build

cmake --build build --parallel

ctest --build-dir build --test-dir build --output-on-failure


#!/bin/bash
set -e
cmake -B build -S . \
  -DCMAKE_TOOLCHAIN_FILE=vcpkg/scripts/buildsystems/vcpkg.cmake \
  -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
echo "✓ Build complete: ./build/EcsGame"
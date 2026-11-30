#!/usr/bin/env bash
set -euo pipefail

# Colab's runtime is temporary; this script installs build tools if needed,
# configures a clean build, runs the test suite and checks external tools.

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_DIR="${ROOT_DIR}/build-colab"

echo "== Spatial Cinema Studio: Colab test =="
echo "Repository: ${ROOT_DIR}"

if ! command -v cmake >/dev/null 2>&1 || ! command -v ninja >/dev/null 2>&1 || ! command -v g++ >/dev/null 2>&1; then
    echo "Installing build dependencies..."
    apt-get update -qq
    DEBIAN_FRONTEND=noninteractive apt-get install -y cmake ninja-build g++
fi

echo
echo "== Toolchain =="
cmake --version | head -n 1
ninja --version
g++ --version | head -n 1

echo
echo "== Configure =="
cmake -S "${ROOT_DIR}" -B "${BUILD_DIR}" \
    -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DSCS_BUILD_TESTS=ON

echo
echo "== Compile =="
cmake --build "${BUILD_DIR}" --parallel 2

echo
echo "== Unit tests =="
ctest --test-dir "${BUILD_DIR}" --output-on-failure

echo
echo "== External tool detection =="
"${BUILD_DIR}/scs" doctor || {
    status=$?
    echo "NOTE: One or more optional external tools were not found in this runtime (exit ${status})."
}

echo
echo "== Colab test finished successfully =="

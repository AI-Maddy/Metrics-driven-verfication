#!/usr/bin/env bash
# Run all unit tests.
# Usage: ./run_unit_tests.sh [--asan] [--tsan] [--ubsan] [--filter <pattern>]
#
# Options:
#   --asan    Build with AddressSanitizer
#   --tsan    Build with ThreadSanitizer
#   --ubsan   Build with UndefinedBehaviourSanitizer
#   --filter  Pass a GoogleTest filter pattern, e.g. "Singleton.*"

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
BUILD_DIR="${SCRIPT_DIR}/build"
SANITIZER_FLAGS=""
GTEST_FILTER=""

while [[ $# -gt 0 ]]; do
    case "$1" in
        --asan)   SANITIZER_FLAGS="-DCMAKE_CXX_FLAGS=-fsanitize=address,undefined -DCMAKE_EXE_LINKER_FLAGS=-fsanitize=address,undefined"; shift ;;
        --tsan)   SANITIZER_FLAGS="-DCMAKE_CXX_FLAGS=-fsanitize=thread           -DCMAKE_EXE_LINKER_FLAGS=-fsanitize=thread"; shift ;;
        --ubsan)  SANITIZER_FLAGS="-DCMAKE_CXX_FLAGS=-fsanitize=undefined        -DCMAKE_EXE_LINKER_FLAGS=-fsanitize=undefined"; shift ;;
        --filter) shift; GTEST_FILTER="--gtest_filter=$1"; shift ;;
        *) echo "Unknown option: $1"; exit 1 ;;
    esac
done

mkdir -p "${BUILD_DIR}"
cd "${BUILD_DIR}"

cmake .. -DCMAKE_BUILD_TYPE=Debug ${SANITIZER_FLAGS} -G Ninja 2>&1
ninja -j"$(nproc)" 2>&1

echo ""
echo "═══ Running unit tests ══════════════════════════════════════════════"
ctest --output-on-failure ${GTEST_FILTER:+--tests-regex "${GTEST_FILTER#--gtest_filter=}"} 2>&1
echo "═══ Done ════════════════════════════════════════════════════════════"

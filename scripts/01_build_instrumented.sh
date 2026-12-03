#!/usr/bin/env bash
# Step 1: build the demo project with Parasoft C/C++test line-coverage
# instrumentation.
#
# Usage:
#   ./scripts/01_build_instrumented.sh [CPPTEST_HOME]
# or set the CPPTEST_HOME environment variable before running.

set -euo pipefail
source "$(dirname "$0")/common.sh"
set_demo_paths

echo "== [1/4] Locating Parasoft C/C++test installation"
find_cpptest_home "${1:-}"
echo "CPPTEST_HOME = $CPPTEST_HOME_RESOLVED"

echo "== [2/4] Detecting compiler configuration"
detect_compiler_id
echo "Compiler id  = $CPPTEST_COMPILER_ID"

echo "== [3/4] Configuring CMake with coverage instrumentation"
rm -rf build
cmake -S . -B build \
    -DCMAKE_BUILD_TYPE=Release \
    -DCPPTEST_COVERAGE=ON \
    -DCPPTEST_HOME="$CPPTEST_HOME_RESOLVED" \
    -DCPPTEST_COMPILER_ID="$CPPTEST_COMPILER_ID"

echo "== [4/4] Building instrumented executable"
cmake --build build --parallel

BIN=build/shipcalc
if [ ! -x "$BIN" ]; then
    echo "ERROR: $BIN was not produced." >&2
    exit 1
fi

# Show how many source files were actually instrumented.
INSTRUMENTED=$(find build/cpptest-coverage -name '*.instr' 2>/dev/null | wc -l)
if [ "$INSTRUMENTED" -eq 0 ]; then
    echo "ERROR: no instrumented sources found; the coverage extension" >&2
    echo "       did not run. Was -DCPPTEST_COVERAGE=ON passed?" >&2
    exit 1
fi
echo "Instrumented source files: $INSTRUMENTED"
coverage_paths
echo
echo "OK: instrumented build complete."
echo "  executable   : $DEMO_ROOT/$BIN"
echo "  coverage data: $COVERAGE_WS"
echo "Next: ./scripts/02_run_coverage_scenarios.sh"

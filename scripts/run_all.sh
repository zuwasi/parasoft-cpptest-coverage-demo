#!/usr/bin/env bash
# Run the whole coverage demo end to end:
#   1. instrument + build
#   2. exercise code paths with a variety of inputs
#   3. generate the Parasoft HTML coverage report
#
# Usage: ./scripts/run_all.sh [CPPTEST_HOME]

set -euo pipefail
DIR="$(cd "$(dirname "$0")" && pwd)"

bash "$DIR/01_build_instrumented.sh" "${1:-}"
bash "$DIR/02_run_coverage_scenarios.sh"
bash "$DIR/03_generate_report.sh" "${1:-}"

echo
echo "All done. Open $(cd "$DIR/.." && pwd)/reports/coverage/report.html"

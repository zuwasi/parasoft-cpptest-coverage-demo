#!/usr/bin/env bash
# Step 3: generate the Parasoft HTML coverage report from the .clog file
# produced by the runs in step 2.
#
# Usage: ./scripts/03_generate_report.sh [CPPTEST_HOME]
#
# License: reads license.properties from the project root. Create it from
# license.properties.example and fill in your Parasoft license settings.

set -euo pipefail
source "$(dirname "$0")/common.sh"
set_demo_paths

echo "== [1/2] Locating Parasoft C/C++test installation"
find_cpptest_home "${1:-}"
echo "CPPTEST_HOME = $CPPTEST_HOME_RESOLVED"

if [ ! -f license.properties ]; then
    echo "ERROR: license.properties not found in $DEMO_ROOT." >&2
    echo "Create it from license.properties.example and fill in your" >&2
    echo "Parasoft license (network/DTP or local license) settings." >&2
    exit 1
fi

if [ ! -s build/cpptest-coverage/shipcalc/shipcalc.clog ]; then
    echo "ERROR: coverage log missing or empty." >&2
    echo "Run ./scripts/02_run_coverage_scenarios.sh first." >&2
    exit 1
fi

echo "== [2/2] Generating HTML coverage report"
coverage_paths
rm -rf "$COVERAGE_REPORT_DIR"

"$CPPTEST_HOME_RESOLVED/cpptestcli" \
    -workspace "$COVERAGE_WS" \
    -localsettings "$DEMO_ROOT/license.properties" \
    -config "builtin://Coverage" \
    -module "$DEMO_ROOT" \
    -input "$COVERAGE_LOG" \
    -report "$COVERAGE_REPORT_DIR"

REPORT="$COVERAGE_REPORT_DIR/report.html"
if [ ! -f "$REPORT" ]; then
    echo "ERROR: report.html was not generated." >&2
    exit 1
fi

echo
echo "OK: coverage report generated."
echo "  HTML report : $REPORT"
echo "  XML data    : $COVERAGE_REPORT_DIR/coverage.xml"
echo "Open report.html in a browser to browse coverage per file and function."

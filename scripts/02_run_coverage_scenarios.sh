#!/usr/bin/env bash
# Step 2: run the instrumented application with a range of inputs so that
# different code paths are exercised. Every run appends to the coverage
# log (.clog); the whole set is turned into a report in step 3.
#
# Usage: ./scripts/02_run_coverage_scenarios.sh

set -euo pipefail
source "$(dirname "$0")/common.sh"
set_demo_paths

BIN=build/shipcalc
if [ ! -x "$BIN" ]; then
    echo "ERROR: $BIN not found. Run ./scripts/01_build_instrumented.sh first." >&2
    exit 1
fi
coverage_paths
rm -f "$COVERAGE_LOG"   # start a fresh coverage session

LOG=coverage_runs.log
: > "$LOG"

# run <description> <expected: ok|err|code:N> <args...>
run() {
    local desc="$1"; shift
    local expect="$1"; shift
    set +e
    "$DEMO_ROOT/$BIN" "$@" >> "$LOG" 2>&1
    local rc=$?
    set -e
    local verdict="PASS"
    if [ "$expect" = "ok" ] && [ $rc -ne 0 ]; then
        verdict="FAIL (rc=$rc)"
    elif [ "$expect" = "err" ] && [ $rc -eq 0 ]; then
        verdict="FAIL (expected error, rc=0)"
    elif [[ "$expect" == code:* ]] && [ "$rc" != "${expect#code:}" ]; then
        verdict="FAIL (rc=$rc, expected ${expect#code:})"
    fi
    if [ "$verdict" = "PASS" ]; then
        echo "PASS: $desc"
    else
        echo "$verdict: $desc"
        FAILED=1
    fi
}

FAILED=0
echo "== Exercising code paths (output goes to $LOG)"

echo "-- happy paths --"
run "help"                          ok  help
run "version"                       ok  version
run "rates"                         ok  rates
run "0.5 kg zone A"                 ok  calc 0.5 20
run "1 kg zone A boundary"          ok  calc 1 100
run "2.5 kg zone B"                 ok  calc 2.5 240
run "5 kg zone B boundary"          ok  calc 5 500
run "8 kg zone C express"           ok  calc 8 750 --express
run "15 kg zone C fragile"          ok  calc 15 900 --fragile
run "22 kg zone D full combo"       ok  calc 22 1500 --express --fragile --insurance=1200
run "27 kg bulk pallet"             ok  calc 27 80
run "volumetric weight dominates"   ok  calc 1 150 --dims=60x50x40
run "insurance boundary 1000.00"    ok  calc 12 200 --insurance=1000
run "insurance above 1000.00"       ok  calc 12 200 --insurance=1001
run "volume discount boundary"      ok  calc 20 1200 --fragile

echo "-- input validation / error paths --"
run "missing arguments"             err calc
run "non-numeric weight"            err calc abc 100
run "non-numeric distance"          err calc 5 xyz
run "negative weight"               err calc -2 100
run "zero weight"                   err calc 0 100
run "overweight"                    err calc 35 100
run "negative distance"             err calc 3 -50
run "bad insurance value"           err calc 2 100 --insurance=abc
run "negative insurance value"      err calc 2 100 --insurance=-5
run "unknown option"                err calc 2 100 --bogus
run "malformed dims"                err calc 2 100 --dims=big
run "unknown command"               err frobnicate
run "no command at all"             err

echo "-- overflow / boundary parsing --"
run "weight overflow (ERANGE)"      err calc 1e999 100
run "distance underflow"            err calc 5 1e-999

echo "-- batch mode (valid, boundary and malformed rows) --"
run "batch file with mixed rows"    code:2  batch data/shipments.csv
run "missing batch file"            code:1  batch data/no_such_file.csv
run "batch without a file path"     err     batch

if [ $FAILED -ne 0 ]; then
    echo
    echo "Some scenarios FAILED, see $LOG"
    exit 1
fi

if [ ! -s "$COVERAGE_LOG" ]; then
    echo "ERROR: no coverage log produced at $COVERAGE_LOG" >&2
    exit 1
fi

echo
echo "OK: all scenarios ran; coverage log: $COVERAGE_LOG ($(wc -c < "$COVERAGE_LOG") bytes)"
echo "Next: ./scripts/03_generate_report.sh"

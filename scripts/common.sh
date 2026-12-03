#!/usr/bin/env bash
# common.sh: shared environment resolution for the shipcalc coverage demo.
# Sourced by the numbered scripts; not meant to be run directly.

set_demo_paths() {
    DEMO_ROOT="$(cd "$(dirname "${BASH_SOURCE[1]}")/.." && pwd)"
    cd "$DEMO_ROOT"
}

# Resolve the Parasoft C/C++test installation directory.
# Order: $CPPTEST_HOME -> $1 (caller hint) -> common default locations.
find_cpptest_home() {
    local hint="${1:-}"
    local candidates=()
    [ -n "$hint" ] && candidates+=("$hint")
    [ -n "${CPPTEST_HOME:-}" ] && candidates+=("$CPPTEST_HOME")
    candidates+=(
        /opt/parasoft/cpptest
        /opt/cpptest
        "$HOME/parasoft/cpptest"
        "$HOME/cpptest"
    )
    CPPTEST_HOME_RESOLVED=""
    for dir in "${candidates[@]}"; do
        if [ -x "$dir/cpptestcli" ] && [ -x "$dir/bin/cpptestcc" ]; then
            CPPTEST_HOME_RESOLVED="$dir"
            return 0
        fi
    done
    echo "ERROR: Parasoft C/C++test installation not found." >&2
    echo "Set the CPPTEST_HOME environment variable, e.g.:" >&2
    echo "  export CPPTEST_HOME=/opt/parasoft/cpptest" >&2
    return 1
}

# Map the installed gcc version to a C/C++test compiler configuration id
# (gcc_<major>-64). Falls back to gcc_10-64 (the extension default) with a
# warning when no exact match is found.
detect_compiler_id() {
    local gcc_major
    gcc_major="$(gcc -dumpfullversion -dumpversion 2>/dev/null | cut -d. -f1)"
    local id="gcc_${gcc_major}-64"
    if "$CPPTEST_HOME_RESOLVED/bin/cpptestcc" -list-compilers 2>/dev/null \
        | grep -q "$id"; then
        CPPTEST_COMPILER_ID="$id"
    else
        echo "WARNING: no C++test compiler config for gcc $gcc_major;" \
             "falling back to gcc_10-64." >&2
        CPPTEST_COMPILER_ID="gcc_10-64"
    fi
}

# The coverage workspace and log file (same layout the CMake extension uses).
coverage_paths() {
    COVERAGE_WS="$DEMO_ROOT/build/cpptest-coverage/shipcalc"
    COVERAGE_LOG="$COVERAGE_WS/shipcalc.clog"
    COVERAGE_REPORT_DIR="$DEMO_ROOT/reports/coverage"
}

#!/usr/bin/env bash
# Remove all build and report artifacts of the coverage demo.
set -euo pipefail
cd "$(dirname "$0")/.."
rm -rf build reports coverage_runs.log
echo "Cleaned: build/, reports/, coverage_runs.log"

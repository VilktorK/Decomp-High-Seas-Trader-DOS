#!/usr/bin/env bash
# Run the platform tests: tools/box tools/check_platform.sh [name ...]
exec python3 "$(dirname "$0")/check_tests.py" platform "$@"

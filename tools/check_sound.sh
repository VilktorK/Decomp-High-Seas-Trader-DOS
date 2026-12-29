#!/usr/bin/env bash
# Run the sound tests: tools/box tools/check_sound.sh [name ...]
exec python3 "$(dirname "$0")/check_tests.py" sound "$@"

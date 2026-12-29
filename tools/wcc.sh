#!/usr/bin/env bash
# usage: tools/wcc.sh <version> <program> [arguments]
#   tools/box tools/wcc.sh watcom95b wcc386 build/test.c -fo=build/test.obj
# Runs a Watcom NT program under Wine in the sandbox, with build/ as the only writable folder.
# The program must have the pinned SHA-256. Use relative paths: Watcom reads "/" as an option.
set -euo pipefail

if [[ $# -lt 2 ]]; then
    printf 'usage: tools/wcc.sh <version> <program> [arguments]\n' >&2
    exit 2
fi
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd -P)"
version=$1
program=${2^^}
shift 2

exe="toolchain/$version/BINNT/$program.EXE"
wanted=$(awk -F'\t' -v path="$exe" '$1 == path { print $2 }' "$root/tools/toolchain-files.tsv")
if [[ -z $wanted ]]; then
    printf 'wcc.sh: %s is not a pinned program\n' "$exe" >&2
    exit 2
fi
if [[ $(sha256sum "$root/$exe" | cut -d' ' -f1) != "$wanted" ]]; then
    printf 'wcc.sh: %s does not have its pinned SHA-256. Do not run it.\n' "$exe" >&2
    exit 3
fi
mkdir -p "$root/build"

# Drive T: is the toolchain folder, so no path that Watcom reads holds a space.
exec "$root/tools/sandbox.sh" --rw "$root/build" -- env \
    WINEPREFIX="$root/build/wineprefix" WINEDEBUG=-all WINEDLLOVERRIDES='mscoree,mshtml=' \
    WATCOM="T:\\$version" INCLUDE="T:\\$version\\H" \
    bash -c '
        if [[ ! -e $WINEPREFIX/dosdevices/t: ]]; then
            wineboot -i >/dev/null 2>&1
            ln -sfn "$1" "$WINEPREFIX/dosdevices/t:"
        fi
        shift
        exec wine "$@"' _ "$root/toolchain" "$root/$exe" "$@"

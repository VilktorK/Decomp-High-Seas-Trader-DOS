#!/usr/bin/env bash
# Decompile every part with Ghidra, into build/<folder>/<part>/code.c (folder: units). Run export.py first.
# GHIDRA_INSTALL_DIR names the folder of Ghidra, which needs Java.
# Ghidra's project and its user settings stay in build/ghidra.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/../.."
headless="${GHIDRA_INSTALL_DIR:?set it to the folder of Ghidra}/support/analyzeHeadless"
export MAXMEM=8G
home="$PWD/build/ghidra/home"
mkdir -p "$home" build/ghidra/project
export HOME="$home" XDG_CONFIG_HOME="$home/config" XDG_CACHE_HOME="$home/cache"
export JAVA_TOOL_OPTIONS="-Duser.home='$home' -Djava.io.tmpdir='$home'"
"$headless" build/ghidra/project hst -import build/ghidra/hst.bin -overwrite \
    -loader BinaryLoader -loader-baseAddr 0x10000 -processor x86:LE:32:default -cspec gcc -noanalysis \
    -scriptPath tools/mapping \
    -postScript ExportUnits.java "$PWD/build/ghidra/functions.tsv" "$PWD/build/ghidra/labels.tsv" \
    "$PWD/build/${1:-units}" > build/ghidra/log.txt 2>&1
# Ghidra ends with 0 also when the script fails.
grep 'ExportUnits:' build/ghidra/log.txt || { tail -40 build/ghidra/log.txt >&2; exit 1; }

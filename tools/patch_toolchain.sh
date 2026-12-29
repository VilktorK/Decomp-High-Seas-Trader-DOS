#!/usr/bin/env bash
# Apply one patch level with its own APPLY batch file in headless DOSBox. Run inside the sandbox:
#   tools/box tools/sandbox.sh --rw build/patch-a -- tools/patch_toolchain.sh a toolchain/watcom95
# The result is build/patch-a/WATCOM, and the output of every patch step is build/patch-a/APPLY.LOG.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
level=$1
from=$2
work=build/patch-$level
upper=${level^^}

mkdir "$work/PATCH"
cp -r --preserve=timestamps "$from" "$work/WATCOM"
chmod -R u+w "$work/WATCOM"
cp --preserve=timestamps -t "$work/PATCH" "toolchain/unpacked/patch-$level/"*
# Working copy of the batch file: each step that does something also writes to the log.
sed -E 's/\r$//; /^echo | bpatch | wlib | copy | del /s/$/ >> C:\\APPLY.LOG/; s/$/\r/' \
    "toolchain/unpacked/patch-$level/APPLY$upper.BAT" > "$work/PATCH/APPLY$upper.BAT"

cat > "$work/dosbox.conf" <<CONF
[cpu]
core=dynamic
cycles=max
[autoexec]
mount c .
c:
cd \\PATCH
call APPLY$upper.BAT C:\\WATCOM -p
echo done > C:\\FINISHED
exit
CONF
cd "$work"
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy timeout 500 dosbox -conf dosbox.conf > dosbox.log 2>&1
test -f FINISHED

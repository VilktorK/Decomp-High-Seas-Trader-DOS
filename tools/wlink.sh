#!/usr/bin/env bash
# usage: tools/wlink.sh <version> <folder under build/> <directive file in that folder>
# The NT build of wlink reserves a 4 KB stack and crashes under Wine, so the DOS build runs in headless DOSBox,
# inside the sandbox, with only that folder writable. In the directive file, T: is the compiler tree and C: the
# folder. wlink's messages are in <folder>/wlink.log. Run it through tools/box.
set -euo pipefail
if [[ $# -ne 3 ]]; then
    printf 'usage: tools/wlink.sh <version> <folder under build/> <directive file>\n' >&2
    exit 2
fi
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd -P)"
version=$1
work="$(cd "$2" && pwd -P)"
[[ $work == "$root"/build/* ]] || { printf 'wlink.sh: %s is not under build/\n' "$work" >&2; exit 2; }

for exe in "toolchain/$version/BIN/WLINK.EXE" "toolchain/$version/BIN/DOS4GW.EXE" "toolchain/$version/BINB/WLIB.EXE"; do
    wanted=$(awk -F'\t' -v path="$exe" '$1 == path { print $2 }' "$root/tools/toolchain-files.tsv")
    if [[ -z $wanted || $(sha256sum "$root/$exe" | cut -d' ' -f1) != "$wanted" ]]; then
        printf 'wlink.sh: %s does not have its pinned SHA-256. Do not run it.\n' "$exe" >&2
        exit 3
    fi
done

rm -f "$work/wlink.log" "$work/FINISHED"
cat > "$work/dosbox.conf" <<CONF
[cpu]
core=dynamic
cycles=max
[autoexec]
mount c .
mount t $root/toolchain/$version
c:
set PATH=T:\\BIN;T:\\BINB
set WATCOM=T:\\
if exist library.lbc T:\\BINB\\WLIB.EXE -q -n -b miles.lib @library.lbc > wlib.log
T:\\BIN\\WLINK.EXE @$3 > wlink.log
echo done > C:\\FINISHED
exit
CONF
# Mount paths with spaces need quotes.
sed -i "s|^mount t .*|mount t \"$root/toolchain/$version\"|" "$work/dosbox.conf"
cd "$work"
"$root/tools/sandbox.sh" --rw "$work" -- env SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy \
    timeout 300 dosbox -conf dosbox.conf > dosbox.log 2>&1
[[ -f FINISHED ]] || { printf 'wlink.sh: DOSBox did not finish: see %s/dosbox.log\n' "$work" >&2; exit 1; }

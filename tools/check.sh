#!/usr/bin/env bash
# Every check of the project on the current source.
#
#     tools/box tools/check.sh [system ...]
#
# Systems: gcc and clang, arm64 and s390x (big-endian) under qemu, win64 under Wine, and mods (gcc, with the
# hooks of mods/). The default is all six. First the DOS build: every function and the whole EXE against the
# original. Then the tests of the platform layer, of the sound and of the mods, the builds of CMakePresets.json, and the
# standalone game for each system: no code of the original in it, and all replays equal to the original, silent and with
# sound. The logs are in build/check/. The first run takes longer, because it also records the original.
#
# No step opens a window. tools/check_modern.py checks the window of the modern game, on the desktop and outside the container.
set -uo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.." || exit 1
root="$PWD"
logs="$root/build/check"
systems=("$@")
[[ ${#systems[@]} -gt 0 ]] || systems=(gcc clang arm64 s390x win64 mods)
mkdir -p "$logs"
failed=0

# step NAME COMMAND...: run it, show its last line, and keep the rest in the log.
step() {
    local name="$1" code=0
    shift
    "$@" > "$logs/$name.log" 2>&1 || code=$?
    if [[ $code -eq 0 ]]; then
        echo "ok      $name: $(tail -n 1 "$logs/$name.log")"
    else
        echo "FAILED  $name (exit $code, build/check/$name.log):"
        tail -n 5 "$logs/$name.log" | cut -c 1-300
        failed=1
    fi
    return $code
}

# standalone SYSTEM: build the headless game and write run.sh, which starts it. Windows and Linux paths may have spaces.
standalone() {
    local system="$1" folder="$logs/$1" program=hst start="" options=()
    case "$system" in
        gcc) options=(-DCMAKE_C_COMPILER=gcc) ;;
        clang) options=(-DCMAKE_C_COMPILER=clang) ;;
        arm64)
            options=(-DCMAKE_SYSTEM_NAME=Linux -DCMAKE_SYSTEM_PROCESSOR=aarch64 -DCMAKE_C_COMPILER=clang
                -DCMAKE_C_COMPILER_TARGET=aarch64-linux-gnu)
            start="qemu-aarch64 -L /usr/aarch64-linux-gnu" ;;
        s390x)
            options=(-DCMAKE_SYSTEM_NAME=Linux -DCMAKE_SYSTEM_PROCESSOR=s390x -DCMAKE_C_COMPILER=clang
                -DCMAKE_C_COMPILER_TARGET=s390x-linux-gnu)
            start="qemu-s390x -L /usr/s390x-linux-gnu" ;;
        win64)
            options=(-DCMAKE_SYSTEM_NAME=Windows -DCMAKE_SYSTEM_PROCESSOR=x86_64
                -DCMAKE_C_COMPILER=x86_64-w64-mingw32-gcc)
            start="wine"
            program=hst.exe ;;
        mods) options=("-DHST_MODS=text;audio" -DCMAKE_BUILD_TYPE=Release) ;;
        *)
            echo "no such system: $system"
            return 2 ;;
    esac
    cmake --fresh -S . -B "$folder" -G Ninja -DHST_HEADLESS=ON "${options[@]}" || return 1
    cmake --build "$folder" || return 1
    {
        echo '#!/bin/sh'
        [[ "$system" != win64 ]] || printf 'export WINEPREFIX="%s" WINEDEBUG=-all WINEDLLOVERRIDES="mscoree,mshtml="\n' "$logs/wine"
        printf 'exec %s "%s" "$@"\n' "$start" "$folder/$program"
    } > "$folder/run.sh"
    chmod +x "$folder/run.sh"
    if [[ "$system" = win64 ]]; then                    # Wine's folder, before many games start at once
        WINEPREFIX="$logs/wine" WINEDEBUG=-all WINEDLLOVERRIDES="mscoree,mshtml=" wineboot -i || return 1
    fi
    python3 tools/check_own_code.py "$folder/$program"
}

# presets: build the modern game as its users do. The preset macos needs a Mac.
presets() {
    local name
    for name in linux windows plain; do
        cmake --fresh --preset "$name" && cmake --build --preset "$name" || return 1
    done
}

# system NAME: everything about the standalone game of one system.
system() {
    step "build-$1" standalone "$1" || return 1
    step "replays-$1" python3 tools/replay.py --all --both --binary "$logs/$1/run.sh"
    step "sound-$1" python3 tools/replay.py --all --both --sound --binary "$logs/$1/run.sh"
    return $failed
}

step match python3 tools/match.py --area game,library,miles --lint --diff 0
step exe python3 tools/build.py --clean --check
step globals python3 tools/gendata.py --check
step platform tools/check_platform.sh
step sound tools/check_sound.sh
step mod-tests python3 tools/check_tests.py mods
step presets presets
# The first system runs alone, because it also records the original's runs that are not stored yet.
system "${systems[0]}" || failed=1
running=()
for name in "${systems[@]:1}"; do
    system "$name" &
    running+=($!)
done
for process in ${running[@]+"${running[@]}"}; do
    wait "$process" || failed=1
done
[[ $failed -eq 0 ]] && echo "every check passed" || echo "a check FAILED"
exit $failed

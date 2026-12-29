#!/usr/bin/env bash
# Make the container high-seas-trader (Ubuntu 24.04) with every tool of the checks, and the Python environment .venv/.
# It needs distrobox with podman or docker. Start it again to add what is missing.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")"
name=high-seas-trader
packages=(
    build-essential cmake ninja-build pkg-config git ca-certificates clang libsdl2-dev      # the modern game
    gcc-mingw-w64-x86-64 g++-mingw-w64-x86-64                                               # its Windows build
    python3 python3-venv                                                                    # tools/*.py
    bubblewrap nasm wine wine64 wine32:i386 dosbox mtools unzip xvfb xauth xdotool          # Watcom and HST.EXE
    qemu-user gcc-aarch64-linux-gnu libc6-dev-arm64-cross gcc-s390x-linux-gnu libc6-dev-s390x-cross     # the other processors
)
if ! distrobox list --no-color | awk -F '|' '{ gsub(/ /, "", $2); print $2 }' | grep -qx "$name"; then
    distrobox create --yes --name "$name" --image docker.io/library/ubuntu:24.04
fi
distrobox enter "$name" -- bash -c '
    set -euo pipefail
    sudo dpkg --add-architecture i386
    sudo apt-get update -q
    sudo DEBIAN_FRONTEND=noninteractive apt-get install -q -y "$@"' _ "${packages[@]}"
tools/box python3 -m venv .venv
tools/box pip install --quiet capstone unicorn numpy pycparser
printf 'Ready: tools/box <command> runs a command in the container %s.\n' "$name"

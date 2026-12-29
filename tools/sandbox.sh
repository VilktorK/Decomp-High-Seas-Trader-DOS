#!/usr/bin/env bash
# usage: tools/sandbox.sh [--detach] [--rw DIR]... -- CMD...
# Runs one command in bubblewrap: no network, the host home, media and runtime sockets hidden,
# the project read-only, and write access only to the --rw directories. Run it inside the container.
# --detach lets the command outlive the caller, for the compile server.
set -euo pipefail

usage() {
    printf 'usage: tools/sandbox.sh [--detach] [--rw DIR]... -- CMD...\n' >&2
    exit 2
}

ROOT="$(cd "$(dirname "$0")/.." && pwd -P)"
rw=()
lifetime=(--die-with-parent)
if [[ ${1:-} == --detach ]]; then
    lifetime=()
    shift
fi
while [[ $# -gt 0 && $1 != -- ]]; do
    [[ $1 == --rw && $# -ge 2 ]] || usage
    [[ -d $2 ]] || { printf 'sandbox.sh: the directory %s does not exist\n' "$2" >&2; exit 2; }
    rw+=("$(cd "$2" && pwd -P)")
    shift 2
done
[[ $# -ge 2 ]] || usage
shift

here="$(pwd -P)"
[[ $here == "$ROOT" || $here == "$ROOT"/* ]] || { printf 'sandbox.sh: run it from inside %s\n' "$ROOT" >&2; exit 2; }

args=(--unshare-net --unshare-pid --unshare-ipc --unshare-uts "${lifetime[@]}" --new-session
      --ro-bind / / --dev /dev --proc /proc)
hidden=(/tmp /var/tmp /run /media /mnt /var/mnt /root /srv)
for home in /home /var/home "$HOME"; do
    [[ -e $home ]] && hidden+=("$(realpath "$home")")
done
declare -A seen=()
for dir in "${hidden[@]}"; do
    [[ -d $dir && -z ${seen[$dir]:-} ]] || continue
    seen[$dir]=1
    args+=(--tmpfs "$dir")
done
args+=(--ro-bind "$ROOT" "$ROOT")
for dir in "${rw[@]}"; do
    args+=(--bind "$dir" "$dir")
done
args+=(--clearenv --setenv HOME /tmp --setenv PATH /usr/bin:/bin --setenv LANG C.UTF-8 --chdir "$here")

exec bwrap "${args[@]}" -- "$@"

#!/usr/bin/env bash
# Check the disks and patches of Watcom 9.5 (tools/toolchain-files.tsv) and unpack each into its own new folder, inside the
# sandbox. Runs nothing from them.
#   tools/box tools/sandbox.sh --rw toolchain/unpacked -- tools/unpack_toolchain.sh
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
down=toolchain/downloads
out=toolchain/unpacked

awk -F'\t' -v folder="$down/" 'index($1, folder) == 1 { print $2 "  " $1 }' tools/toolchain-files.tsv | sha1sum -c --quiet

fresh() {
    mkdir "$out/$1"
}

for n in 01 02 03 04 05 06 07 08 09 10; do
    fresh "disk$n"
    TZ=UTC MTOOLS_SKIP_CHECK=1 mcopy -s -m -n -i "$down/disk$n/W9532_$n.img" '::*' "$out/disk$n/"
done
for x in a b c; do
    fresh "patch-$x"
    TZ=UTC unzip -q "$down/patch-$x/c32_$x.zip" -d "$out/patch-$x"
done

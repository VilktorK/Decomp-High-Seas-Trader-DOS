# The compilers: Watcom C/C++ 9.5 and 10.0

Only the byte-accurate `HST.EXE` needs them. They are commercial programs, so this project neither has them nor links to them: bring
your own copy. `tools/toolchain-files.tsv` holds the hash of every file that this work was done with, SHA-1 for the disks and
patches of 9.5 and SHA-256 for every installed file.

## Safety

- Scan your disks and patches for viruses before you run anything from them.
- Run every program from them only through `tools/sandbox.sh`: no network, home folder and media hidden, project read-only, writes
  only to the folders that the command names. All tools here do so.
- `tools/unpack_toolchain.sh` stops at a disk or patch with another SHA-1, and `tools/wcc.sh` at a program with another SHA-256.
  Find out why before you go on.

## Versions

| Folder | Content | Used for |
|---|---|---|
| `toolchain/watcom95` | Release 9.5 | The next step |
| `toolchain/watcom95a` | 9.5 + patch a (August–September 1993) | The next step |
| `toolchain/watcom95b` | + patch b (January–February 1994) | The game, its graphics library, and the linker |
| `toolchain/watcom95c` | + patch c (June–July 1994) | Comparisons only |
| `toolchain/watcom100` | Release 10.0 (May 1994) | The Miles library |

The Miles library was built with 10.0: it loads the register arguments of library calls from last to first, which no 9.5 release
does. `data/flags.csv` names the release and flags of each area and unit.

## Install

Put the images of the ten 32-bit disks and the three patches where `tools/toolchain-files.tsv` names them:
`toolchain/downloads/disk01/W9532_01.img` to `disk10/W9532_10.img`, and `toolchain/downloads/patch-a/c32_a.zip` to
`patch-c/c32_c.zip`. Then:

```sh
mkdir -p toolchain/unpacked
tools/box tools/sandbox.sh --rw toolchain/unpacked -- tools/unpack_toolchain.sh
mkdir -p build/install
tools/box tools/sandbox.sh --rw build/install -- tools/install_toolchain.sh
cp -r --preserve=timestamps build/install/WATCOM toolchain/watcom95
mkdir -p build/patch-a
tools/box tools/sandbox.sh --rw build/patch-a -- tools/patch_toolchain.sh a toolchain/watcom95
cp -r --preserve=timestamps build/patch-a/WATCOM toolchain/watcom95a
# The same for b (from watcom95a) and c (from watcom95b).
tools/box python3 -I tools/check_patches.py
```

`install_toolchain.sh` runs Watcom's own `INSTALL.EXE` in DOSBox on a virtual display. Its 14 questions are pre-answered in a
working copy of `INSTALL.SCR`: DOS and Windows NT hosted tools, all 32-bit targets except NetWare, no examples and no help. Pictures
of the screen are in `build/install/capture/`.

`toolchain/watcom100` is the folder of an installed 10.0, with the file names in upper case.

## Running it

`tools/compile_server.py` compiles for `match.py` and `build.py`. It runs the Windows NT compilers 9.5b and 10.0 in
`tools/fastcc/loader.c`, a small Linux program that maps the `EXE` and answers the few Windows calls that it makes. That is
about 30 times faster than Wine and gives the same object files: `tools/compile_server.py --compare` compiles files both
ways. It runs in the sandbox like Wine.

`tools/wcc.sh` uses the Windows NT build (`BINNT`) under Wine. Drive `T:` is `toolchain/`. The Wine prefix is
`build/wineprefix`, made on the first run.

The NT and DOS builds of 9.5c were compared on one file: the object files are equal except for the source path
in the header record and in the dependency comments.

## Open Watcom

Open Watcom is the later, published release of this compiler (`github.com/open-watcom`). Its oldest published source, of 2002, was
read to learn how the code generator decides. Nothing here builds it, runs it, or copies code from it. The rules that it suggested,
and that the original compilers confirm, are in [codegen.md](codegen.md).

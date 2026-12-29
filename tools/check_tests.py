#!/usr/bin/env python3
"""Build and run the C and C++ tests of tests/<folder> with GCC and Clang.

    tools/box python3 tools/check_tests.py platform [name ...]

A test tests/<folder>/<name>.c or .cpp has a main that returns 0 when it passes. Its comment lines say what it needs:

    /* SOURCES: src/platform/runtime/print.c src/platform/runtime/random_time.c */
    /* LIBS: sdl2 */
    /* FLAGS: -DHST_MODS */

A file tests/<folder>/<name>.py, when there is one, runs first, sandboxed, with the output folder as argument. It
writes what the test compares against, such as the results of the original's code in the emulator. The test gets
two arguments: that folder and the folder of the original game.
"""
import os
import re
import shlex
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FLAGS = ["-Wall", "-Werror", "-g", "-O1", "-Isrc", "-Isrc/include", "-Isrc/platform",
         "-Ithird_party/nuked-opl3"]


def words(text, key):
    return [w for found in re.findall(r"/\*\s*%s:(.*?)\*/" % key, text) for w in found.split()]


def run(command, **options):
    done = subprocess.run(command, cwd=ROOT, capture_output=True, text=True, errors="replace", timeout=600, **options)
    if done.returncode:
        print(f"$ {shlex.join(map(str, command))}\n{(done.stdout + done.stderr)[-3000:]}\n-> {done.returncode}")
    return done.returncode == 0


def check(path):
    folder = ROOT / "build/tests" / path.parent.name / path.stem
    folder.mkdir(parents=True, exist_ok=True)
    generator = path.with_suffix(".py")
    if generator.exists():
        if not run([ROOT / "tools/sandbox.sh", "--rw", folder, "--", sys.executable, generator, folder]):
            return False
    text = path.read_text()
    libraries = words(text, "LIBS")
    extra = []
    if libraries:
        extra = subprocess.run(["pkg-config", "--cflags", "--libs", *libraries], capture_output=True, text=True,
                               check=True).stdout.split()
    language = ["-std=c99"] if path.suffix == ".c" else ["-lstdc++"]
    for compiler in ("gcc", "clang"):
        program = folder / f"test-{compiler}"
        if not run([compiler, *FLAGS, *words(text, "FLAGS"), path, *words(text, "SOURCES"), "-o", program, *extra, "-lm",
                    *language]):
            return False
        environment = dict(os.environ, SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy")
        if not run([program, folder, ROOT / "original"], env=environment):
            return False
    return True


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    tests = sorted((ROOT / "tests" / sys.argv[1]).glob("*.c*"))
    if sys.argv[2:]:
        tests = [t for t in tests if t.stem in sys.argv[2:]]
    if not tests:
        sys.exit(f"no tests in tests/{sys.argv[1]}")
    failed = [t.stem for t in tests if not check(t)]
    print(f"{len(tests)} tests, {len(failed)} failed: {' '.join(failed)}")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Check that every step of APPLYA, APPLYB and APPLYC took effect. Run as `python3 -I`.

bpatch replaces a file only when the result has the checksum that the patch names, so a changed
file is the file that the patch author made. It also stamps programs with "WATCOM patch level .x"."""
import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parent.parent
TREES = {"a": ("watcom95", "watcom95a"), "b": ("watcom95a", "watcom95b"), "c": ("watcom95b", "watcom95c")}


def find(tree, dos_path):
    path = ROOT / "toolchain" / tree
    for part in dos_path.split("\\")[2:]:
        matches = [p for p in path.iterdir() if p.name.upper() == part.upper()] if path.is_dir() else []
        if not matches:
            return None
        path = matches[0]
    return path


def main():
    bad = 0
    for level, (before, after) in TREES.items():
        batch = (ROOT / f"toolchain/unpacked/patch-{level}/APPLY{level.upper()}.BAT").read_text("cp437")
        steps = re.findall(r"^if exist (%1\\\S+) if exist (\S+) (bpatch|wlib|copy)\b", batch, re.I | re.M)
        stamp = f"WATCOM patch level .{level}".encode()
        counts, problems = {}, []
        for target, patch, tool in steps:
            dos = "C:\\WATCOM" + target[2:]
            if target.upper().endswith("\\NUL"):  # a test for the folder, before a file is copied into it
                continue
            old, new = find(before, dos), find(after, dos)
            if not any(p.name.upper() == patch.upper() for p in (ROOT / f"toolchain/unpacked/patch-{level}").iterdir()):
                counts["no patch file"] = counts.get("no patch file", 0) + 1
                continue
            if old is None:
                counts["not installed"] = counts.get("not installed", 0) + 1
                continue
            counts[tool.lower()] = counts.get(tool.lower(), 0) + 1
            if new is None:
                problems.append(f"{target}: missing after the patch")
            elif tool.lower() != "copy" and old.read_bytes() == new.read_bytes():
                problems.append(f"{target}: unchanged by {tool} ({patch})")
            elif tool.lower() == "bpatch" and stamp in new.read_bytes()[-64:]:
                counts["stamped"] = counts.get("stamped", 0) + 1
        print(f"patch {level}: {len(steps)} steps, {counts}, {len(problems)} problems")
        for line in problems:
            print("   ", line)
        bad += len(problems)
    raise SystemExit(1 if bad else 0)


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Try many forms of one function in a few compiles, 40 forms each (tools/variants.py compiles the whole file for each form).

    tools/box python3 tools/batch.py FORMS.json                 # score every form, the best first
    tools/box python3 tools/batch.py FORMS.json --show LABEL    # the difference that one form leaves
    tools/box python3 tools/batch.py FORMS.json --write LABEL   # put one form into its part, then run match.py on it
    tools/box python3 tools/batch.py FORMS.json --body FILE     # the same three on a body of your own: FILE is made from
                                                                # the part when it is not there, and the part stays as it is
    tools/box python3 tools/batch.py 0xADDR --body FILE --match # does FILE match in its original file, and what would be lost

FORMS.json holds edits of the body as it stands in the part, each a pair [old text, new text]:

    {"0x5152C": {"no local": [["    int deg;\\n", ""], ["deg + 90", "(int)bearing + 90"]], "swap": [...]}}

--whole compiles each form alone and behind the other functions of its file. Use it for the last ties of registers and slots:
without it one and the same form can get another score at another place in the batch.

The score counts the lines that differ, registers and stack slots included, and leaves out jump distances. 0 means that the
function stands alone with the same code: match.py decides whether it matches in its file.
"""
import argparse
import collections
import difflib
import itertools
import json
import os
import re
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import join                                                 # noqa: E402
import match                                                # noqa: E402
import permute                                              # noqa: E402

SIZE, SOURCE = 40, 280000      # the most forms, and characters of source, that one compile takes


def plain(line):
    """A line of the listing without the distance of a jump and the target of a call."""
    return re.sub(r"^(j[a-z]+|call) .*", r"\1", line)


def difference(target, listing, context=0):
    """The lines that differ, as in a diff, with CONTEXT equal lines around them.

    The two listings are aligned without registers and slots. A diff of the full lines goes astray in a long function,
    where the same few lines return a hundred times."""
    ours, theirs = [plain(x) for x in target.settle(listing)], [plain(x) for x in target.theirs]
    shape = [[permute.skeleton(x) for x in side] for side in (theirs, ours)]
    lines = []
    for tag, i, j, k, l in difflib.SequenceMatcher(None, *shape, autojunk=False).get_opcodes():
        if tag == "equal":
            for equal, pairs in itertools.groupby(zip(theirs[i:j], ours[k:l]), key=lambda p: p[0] == p[1]):
                pairs = list(pairs)
                lines += [" " + a for a, _ in pairs] if equal else ["-" + a for a, _ in pairs] + ["+" + b for _, b in pairs]
        else:
            lines += ["-" + a for a in theirs[i:j]] + ["+" + b for b in ours[k:l]]
    near = {n + d for n, line in enumerate(lines) if line[0] != " " for d in range(-context, context + 1)}
    out, last = [], None
    for n in sorted(near & set(range(len(lines)))):
        if context and last != n - 1:
            out.append(f"@@ line {n + 1} @@")
        out.append(lines[n])
        last = n
    return out


def at_its_place(target, bodies, folder):
    """[listing or None] of each body, compiled on its own behind the functions of its file.

    Watcom breaks ties by the order in which it meets values, and a copy behind other copies can come out differently."""
    unit = match.unit_of(target.part)
    text = join.joined_text([path for _, path in match.file_parts(target.part)], unit)
    start = re.search(rf"/\* FUNCTION: HST 0x{target.address:08X} \*/", text, re.IGNORECASE).end()
    text, settings = text[:start], (target.settings[0], target.settings[1].split())

    def one(numbered):
        number, body = numbered
        path = folder / f"w{number}.c"
        path.write_text(f"{text}\n{target.signature}\n{body}\n")
        data, _ = permute.compile_c(path, *settings)
        if data is None:
            return None
        module = permute.omf.parse(data)[0]
        segment = next(s for s in module.segments if s.name == "_TEXT")
        code, index = bytearray(segment.data), module.segments.index(segment)
        for fixup in segment.fixups:
            if not fixup.self_relative:
                code[fixup.offset:fixup.offset + 4] = bytes(len(code[fixup.offset:fixup.offset + 4]))
        code = bytes(code)
        offset = next(p.offset for p in module.publics if p.segment == index and match.Unit.base(p.name) == target.name)
        listing = target.listing(code, offset, len(code), lambda at: code[at:at + 120], offset, open_jumps=True)
        while len(listing) > len(target.theirs) and listing[-1] in ("nop", "mov eax, eax", "add byte ptr [eax], al"):
            listing.pop()
        return listing

    with ThreadPoolExecutor(4) as pool:
        return list(pool.map(one, enumerate(bodies)))


def apply(body, edits):
    """(the changed body, None) or (None, the text that is not there)."""
    for old, new in edits:
        if old not in body:
            return None, old
        body = body.replace(old, new)
    return body, None


def in_its_file(original, target, body):
    """The verdict of match.py on BODY in a copy of its part, and the functions of the file that lose their match."""
    text = target.path.read_text()
    copy = permute.ROOT / f"src/{target.path.parts[-3]}/try/batch-{os.getpid()}/{target.path.name}"
    before, _, _ = match.compare_file(original, target.path)
    copy.parent.mkdir(parents=True)
    try:
        copy.write_text(text.replace(target.body, body))
        after, _, message = match.compare_file(original, copy)
    finally:
        copy.unlink()
        copy.parent.rmdir()
    if target.address not in after:
        return f"does not compile: {message}"
    lost = [f"0x{a:05X}" for a, v in before.items() if a != target.address and v.status in ("match", "tail")
            and (a not in after or after[a].status not in ("match", "tail"))]
    return after[target.address].status + (f", but {', '.join(lost)} would lose their match" if lost else "")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("forms", help="the file with the forms, or only an address")
    parser.add_argument("--body", type=Path, help="work on the body in this file and not on the part")
    parser.add_argument("--match", action="store_true", help="only the verdict of match.py on the body")
    parser.add_argument("--whole", action="store_true", help="compile each form alone, at its place in its original file: "
                        "slower, and the only exact score when registers or slots tie")
    parser.add_argument("--show", metavar="LABEL")
    parser.add_argument("--write", metavar="LABEL")
    parser.add_argument("--top", type=int, default=12, help="how many scores to list")
    arguments = parser.parse_args()
    original = match.Original()
    work = {arguments.forms: {}} if arguments.forms.startswith("0x") else json.loads(Path(arguments.forms).read_text())
    for address, forms in work.items():
        target = permute.Target(original, int(address, 16), None)
        if arguments.body and not arguments.body.exists():
            arguments.body.parent.mkdir(parents=True, exist_ok=True)
            arguments.body.write_text(target.body + "\n")
        start = arguments.body.read_text().strip() if arguments.body else target.body
        if arguments.match:
            print(f"{address} {target.name}: {in_its_file(original, target, start)}")
            continue
        folder = permute.ROOT / f"build/try/batch/{address[2:]}-{os.getpid()}"
        bodies, missing = {"now": start}, collections.Counter()
        for label, edits in forms.items():
            body, text = apply(start, edits)
            if body is None:
                missing[text.strip()[:60]] += 1
            else:
                bodies[label] = body
        chosen = arguments.show or arguments.write
        if chosen and chosen not in bodies:
            sys.exit(f"batch.py: {address} has no form {chosen!r}, or its text is not in the body")
        if arguments.write and arguments.body:
            arguments.body.write_text(bodies[chosen] + "\n")
            print(f"written: {arguments.body}")
            continue
        if arguments.write:
            text = target.path.read_text()
            if text.count(target.body) != 1:
                sys.exit(f"batch.py: the body does not stand once in {target.path}")
            partial = target.path.with_suffix(".tmp")
            partial.write_text(text.replace(target.body, bodies[chosen]))
            partial.replace(target.path)
            print(f"written: {target.path.relative_to(permute.ROOT)}")
            continue
        labels = [chosen] if chosen else list(bodies)
        folder.mkdir(parents=True)
        try:
            context = 3 if chosen else 0
            if arguments.whole:
                listings = at_its_place(target, [bodies[label] for label in labels], folder)
                results = [None if x is None else difference(target, x, context) for x in listings]
            else:
                results = []
                size = max(2, min(SIZE, SOURCE // max(map(len, bodies.values()))))
                for n in range(0, len(labels), size):
                    results += target.evaluate([bodies[label] for label in labels[n:n + size]], folder, "",
                                               lambda raw, listing: difference(target, listing, context))
        finally:
            for file in folder.iterdir():
                file.unlink()
            folder.rmdir()
        if chosen:
            print("\n".join(results[0]) if results[0] is not None else "does not compile")
            continue
        scores = collections.defaultdict(list)
        for label, lines in zip(labels, results):
            scores[None if lines is None else sum(x[0] in "+-" for x in lines)].append(label)
        now = next(k for k, v in scores.items() if "now" in v)
        print(f"{address} {target.name}: {len(labels) - 1} forms, now {now}")
        for text, count in missing.items():
            print(f"  {count} forms left out: not in the body: {text!r}")
        if None in scores:
            print(f"  {len(scores[None])} do not compile: {', '.join(scores[None][:5])}")
        for score in sorted(k for k in scores if k is not None)[:arguments.top]:
            print(f"  {score:5} {len(scores[score]):4} forms: {', '.join(scores[score][:7])}")


if __name__ == "__main__":
    main()

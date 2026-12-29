"""Replay files: input events at virtual milliseconds. docs/replays.md describes the form."""

KEYS = {"enter": 13, "esc": 27, "space": 32, "backspace": 8, "tab": 9}
# Keys that send 0 and then a scan code.
EXTENDED = {"up": 72, "down": 80, "left": 75, "right": 77, "home": 71, "end_": 79, "pgup": 73, "pgdn": 81, "alt_x": 45,
            **{f"f{i}": 58 + i for i in range(1, 11)}}


class Replay:
    def __init__(self, path):
        self.events, self.sets, self.files, self.options = [], [], {}, []
        time = 0
        for number, line in enumerate(path.read_text().split("\n"), 1):
            words = line.split("#", 1)[0].split()
            if not words:
                continue
            try:
                if words[0] == "set":                   # before the first instruction
                    self.sets.append((words[1], words[2], int(words[3], 0)))
                elif words[0] == "file":
                    self.files[words[1].upper()] = path.parent / words[2]
                elif words[0] == "option":
                    self.options.append(words[1])
                else:
                    time = time + int(words[0][1:]) if words[0].startswith("+") else int(words[0])
                    self.events += self.event(time, words[1:])
            except (IndexError, ValueError, KeyError) as error:
                raise SystemExit(f"{path}:{number}: cannot read {line.strip()!r} ({error})")
        self.events.sort(key=lambda e: e[0])            # equal times keep the order of the file

    @staticmethod
    def event(time, words):
        kind, rest = words[0], words[1:]
        if kind == "set":                       # a set line with a time: at that time
            return [(time, "set", rest[0], rest[1], int(rest[2], 0))]
        if kind == "peek":                      # print a value, for finding the way; not for finished replays
            return [(time, "peek", rest[0], rest[1])]
        if kind == "move":
            return [(time, "move", int(rest[0]), int(rest[1]))]
        if kind in ("down", "up"):
            return [(time, kind, 2 if rest and rest[0] == "right" else 1)]
        if kind == "click":                     # move, press, and release 200 ms later
            button = 2 if rest[2:] == ["right"] else 1
            return [(time, "move", int(rest[0]), int(rest[1])), (time + 100, "down", button),
                    (time + 300, "up", button)]
        if kind == "key":
            name = rest[0]
            if name in EXTENDED:
                return [(time, "key", 0), (time, "key", EXTENDED[name])]
            return [(time, "key", KEYS[name] if name in KEYS else ord(name))]
        if kind == "type":
            return [(time + 100 * i, "key", ord(c)) for i, c in enumerate(" ".join(rest))]
        if kind == "shot":
            return [(time, "shot", rest[0])]
        if kind == "end":
            return [(time, "end")]
        raise KeyError(kind)

#!/usr/bin/env python3
"""Play a replay on the window of the modern game, with real mouse and key events.

    python3 tools/play.py REPLAY OUT [--binary FILE] [--settings FILE] [--wine] [--search]

It takes the click, move, down, up, key, type, shot, file and option lines of docs/replays.md. The clock is the real one, so a
run takes as long as the replay, and the pictures are for the eye or for a compare by place, not for a checksum. Each shot is
OUT/<name>.png, a picture of the window. The game writes OUT/settings.ini, or the file of --settings, and its messages go to
OUT/console.txt. With --search the game gets no --game and looks for its folder itself, as the player's does.

The game runs silently in a window of gamescope on the desktop (tools/gamescope.py). Keep the pointer of the desktop out of
that window, because it would move the game's. The folder of the game is a copy in OUT, deleted after the run.
"""
import argparse
import re
import shutil
import sys
import time
from pathlib import Path

from gamescope import ROOT, Display, signal_scope

PROTONS = Path.home() / ".local/share/Steam/compatibilitytools.d"
WINE = ROOT / "build/play/wine"
KEYS = {"enter": "Return", "esc": "Escape", "space": "space", "backspace": "BackSpace", "tab": "Tab", "up": "Up",
        "down": "Down", "left": "Left", "right": "Right", "home": "Home", "end_": "End", "pgup": "Prior", "pgdn": "Next",
        "alt_x": "alt+x", **{f"f{n}": f"F{n}" for n in range(1, 11)}}
BUTTONS = {"left": "1", "right": "3"}


def settings(path):
    """{name: number or text} of a settings file; the ones that it lacks have their default."""
    lines = path.read_text().splitlines() if path.exists() else []
    pairs = (line.split(" = ", 1) for line in lines if " = " in line)
    return {name: int(value) if value.isdigit() else value for name, value in pairs}


def area(chosen, width, height):
    """(x, y, width, height) of the picture in a window of this size, by the settings of mods/display."""
    rows = 200 if chosen.get("window.square") else 240
    scaling = chosen.get("window.scaling", 0)
    if scaling == 3:
        return 0, 0, width, height
    fit = min(width / 320, height / rows)
    scale = [chosen.get("window.multiple") or max(1, int(fit)), fit, max(width / 320, height / rows)][scaling]
    w, h = int(320 * scale + 0.5), int(rows * scale + 0.5)
    return int((width - w) / 2), int((height - h) / 2), w, h


def press(button):
    """The words of xdotool for a click. They follow a move in the same call, so that the pointer of the desktop has little time to
    come in between."""
    return "sleep", 0.05, "mousedown", BUTTONS[button], "sleep", 0.2, "mouseup", BUTTONS[button]


class Player:
    """The game in a window. Use it with `with`."""

    def __init__(self, out, binary, settings_file=None, options=(), files=(), wine=False, search=False, record=None):
        self.out, self.wine = Path(out).resolve(), wine
        self.settings_file = Path(settings_file or self.out / "settings.ini").resolve()
        self.command = [Path(binary).resolve(), *(() if search else ("--game", self.out / "game")), "--settings", self.settings_file,
                        *options]
        self.files, self.record = files, record
        self.display = Display(self.out)

    def __enter__(self):
        game = self.out / "game"
        shutil.rmtree(game, ignore_errors=True)
        shutil.copytree(ROOT / "original", game)
        for name, source in self.files:
            shutil.copy(source, game / name)
        self.display.__enter__()
        try:
            self.start()
        except BaseException:
            self.__exit__()
            raise
        return self

    def start(self):
        env = {"SDL_AUDIODRIVER": "disk" if self.record else "dummy", "SDL_DISKAUDIOFILE": str(self.record),
               "XDG_DATA_HOME": str(self.out)}
        if self.wine:
            del self.display.env["SDL_VIDEODRIVER"]         # the SDL of Windows has no x11
            wine = max(PROTONS.glob("GE-Proton*"), key=lambda path: list(map(int, re.findall(r"\d+", path.name)))) / "files/bin/wine"
            env |= {"WINEPREFIX": str(WINE), "WINEDEBUG": "-all",
                    "WINEDLLOVERRIDES": "mscoree,mshtml,winepulse.drv,winealsa.drv="}
            # Wine hides SDL_AUDIODRIVER from its programs, so a batch file sets it.
            program = " ".join(f'"{word}"' for word in (f"Z:{self.command[0]}".replace("/", "\\"), *self.command[1:]))
            script = self.out / "start.bat"
            script.write_text(f"@set SDL_AUDIODRIVER={env['SDL_AUDIODRIVER']}\n@{program}\n")
            self.command = [wine, "cmd", "/c", f"Z:{script}".replace("/", "\\")]
        self.console = (self.out / "console.txt").open("w")
        self.game = self.display.launch(self.command, env, self.console)
        deadline = time.monotonic() + 180                   # Wine makes its folder on the first start
        while self.window is None:
            if self.game.poll() is not None or time.monotonic() > deadline:
                sys.exit(f"the game showed no window: {(self.out / 'console.txt').read_text()[-2000:]}")
            time.sleep(0.1)
        self.began = time.monotonic() + (10 if self.wine else 0)    # Wine loses the input of the first seconds

    def __exit__(self, *problem):
        self.display.__exit__()
        shutil.rmtree(self.out / "game", ignore_errors=True)

    def memory(self):
        """The folder with what the game keeps for its player: its memory of the game's folder, and the SoundFonts."""
        user = next(WINE.glob("drive_c/users/*/AppData/Roaming"), WINE) if self.wine else self.out
        return user / "High Seas Trader"

    @property
    def window(self):
        """The window of the game, or None. SDL makes a second one when it chooses how to draw."""
        return next(iter(self.x("search", "--onlyvisible", "--name", "^High Seas Trader$", check=False).split()[::-1]), None)

    def x(self, *words, check=True):
        return self.display.x(*words, check=check)

    def size(self):
        """(width, height) of the window."""
        found = dict(line.split("=") for line in self.x("getwindowgeometry", "--shell", self.window).split())
        return int(found["WIDTH"]), int(found["HEIGHT"])

    def area(self):
        """The place of the picture in the window."""
        return area(settings(self.settings_file), *self.size())

    def move(self, x, y, *then):
        """Move to a pixel of the game's picture."""
        left, top, width, height = self.area()
        self.move_window(left + (x + 0.5) * width / 320, top + (y + 0.5) * height / 200, *then)

    def move_window(self, x, y, *then):
        """Move to a pixel of the window. Gamescope adds the place of the window itself."""
        self.x("mousemove", int(x), int(y), *then)

    def click(self, x, y, button="left"):
        self.move(x, y, *press(button))

    def click_window(self, x, y):
        self.move_window(x, y, *press("left"))

    def key(self, name):
        self.x("key", KEYS.get(name, name))

    def shot(self, name):
        path = self.out / f"{name}.png"
        self.display.picture(self.window, path)
        return path

    def quit(self):
        """Ask the game to end, and return its exit code. SDL makes a signal the same event as the button of the window."""
        if self.wine:
            self.x("key", "alt+F4")
        else:
            signal_scope(self.display.game_unit, "TERM")
        return self.game.wait(20)


def read(path):
    """[(milliseconds, words)] of a replay, its options and its files."""
    events, options, files, now = [], [], [], 0
    for number, line in enumerate(path.read_text().splitlines(), 1):
        words = line.split("#")[0].split()
        if not words:
            continue
        if words[0] == "option":
            options += words[1:]
        elif words[0] == "file":
            files.append((words[1], path.parent / words[2]))
        elif words[0] == "set" or words[1:2] == ["set"]:
            sys.exit(f"{path}:{number}: the window cannot set a variable of the game")
        else:
            now = now + int(words[0][1:]) if words[0][0] == "+" else int(words[0])
            events.append((now, words[1:]))
    return events, options, files


def play(player, events):
    for when, (kind, *rest) in events:
        time.sleep(max(0.0, player.began + when / 1000 - time.monotonic()))
        if player.game.poll() is not None:
            sys.exit(f"the game ended with {player.game.returncode} before the event at {when} ms")
        if kind == "click":
            player.click(int(rest[0]), int(rest[1]), *rest[2:])
        elif kind == "move":
            player.move(int(rest[0]), int(rest[1]))
        elif kind in ("down", "up"):
            player.x("mouse" + kind, BUTTONS[rest[0] if rest else "left"])
        elif kind == "key":
            player.key(rest[0])
        elif kind == "type":
            player.x("type", "--delay", 100, " ".join(rest))
        elif kind == "shot":
            player.shot(rest[0])
        elif kind != "end":
            sys.exit(f"no such event: {kind}")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("replay", type=Path)
    parser.add_argument("out", type=Path)
    parser.add_argument("--binary", type=Path, default=ROOT / "build/modern/linux/hst")
    parser.add_argument("--settings", type=Path)
    parser.add_argument("--wine", action="store_true")
    parser.add_argument("--search", action="store_true")
    args = parser.parse_args()
    events, options, files = read(args.replay)
    with Player(args.out, args.binary, args.settings, options, files, args.wine, args.search) as player:
        play(player, events)
    print(f"{args.out}: {', '.join(sorted(p.name for p in args.out.glob('*.png')))}")


if __name__ == "__main__":
    main()

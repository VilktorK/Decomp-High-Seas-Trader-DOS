#!/usr/bin/env python3
"""Build the modern game by its presets and check its window.

    python3 tools/check_modern.py [linux] [windows] [plain]

Each build plays tests/mods/port.txt, the way to the first port, in a window of gamescope on the desktop (tools/play.py),
windows with the Wine of Proton. Linux and windows start without --game: the first start asks for the folder, gets it from the
keys, and the next one knows it. The text at the screen's resolution is off at first. Then the bar opens on F1, a click sets
each entry of the Window menu, and the bar closes. The picture must stand where the setting says, with the same pixels, and no
click may reach the game, which would open the menu of the port. At last that menu opens, and its text must be the same as in
plain when the Rendering menu sets it off, and another when it is on. The Audio menu gives the music to a SoundFont of
tests/mods/synth.py, in which every note is the same high tone, and back: the sound goes into a file, and has this tone only
then. The pictures are in build/play/<build>/.

It runs outside the container, on a Wayland desktop with systemd, and needs gamescope, xdotool and ImageMagick, and for windows a
GE-Proton in Steam's compatibilitytools.d. It plays in real time, so it can fail while the computer is overloaded.
"""
import array
import math
import operator
import subprocess
import sys
import time
from collections import namedtuple

from gamescope import ROOT, SIZE
from play import Player, area, play, read, settings

LETTERING = 24                                              # the size of the bar's letters for the places below
MENUS = {"window": (40, 12), "text": (157, 12), "audio": (248, 12)}
ROWS = {"window.fullscreen": (65, (190, 311)), "window.size": (106, (190, 307, 380, 454, 528)),
        "window.scaling": (154, (190, 341, 417, 497)), "window.multiple": (226, (190, 307, 380, 454, 528)),
        "window.square": (267, (190, 360)), "window.smooth": (308, (190, 295)),
        "text.on": (65, (130, 130)), "text.lettering": (106, (284, 413)), "audio.music": (65, (396, 565))}
PANEL = (82, 43, 160, 80)                                   # the menu of the port in the picture: x, y, width, height
POINTER = (240, 89)                                         # as at the end of port.txt
SAME = 0.95                                                 # of the pixels: birds and people move in the port. One pixel beside
                                                            # its place, a picture of 700 x 525 has 0.77
TEXT_SAME = 0.8                                             # of the menu: what is not a letter of either kind
TOLERANCE = 24                                              # of a colour, where the picture is scaled smoothly
RATE, TONE = 44100, 3150                                    # the sound, and the tone of signal.sf2
failures = []

Shot = namedtuple("Shot", "width height rgb")


def check(good, text):
    if not good:
        failures.append(text)
        print(f"FAILED: {text}")


def pixels(path):
    size = subprocess.run(["identify", "-format", "%w %h", path], check=True, capture_output=True, text=True).stdout
    raw = subprocess.run(["convert", path, "-depth", "8", "rgb:-"], check=True, capture_output=True).stdout
    return Shot(*map(int, size.split()), raw)


def sample(shot, place):
    """The colour in the middle of each of the 320 by 200 pixels, None where the window does not show it."""
    left, top, width, height = place
    columns = [int(left + (x + 0.5) * width / 320) for x in range(320)]
    rows = [int(top + (y + 0.5) * height / 200) for y in range(200)]
    return [shot.rgb[3 * (y * shot.width + x):][:3] if 0 <= x < shot.width and 0 <= y < shot.height else None
            for y in rows for x in columns]


def same(got, picture):
    """The share of the visible pixels that are those of the picture."""
    seen = [(a, b) for a, b in zip(got, picture) if a is not None]
    return sum(all(abs(p - q) <= TOLERANCE for p, q in zip(a, b)) for a, b in seen) / len(seen)


def border(shot, place):
    """Whether all around the picture is black."""
    left, top, width, height = place
    left, right = max(left, 0), min(left + width, shot.width)
    for y in range(shot.height):
        row = shot.rgb[3 * shot.width * y:3 * shot.width * (y + 1)]
        if any(row[:3 * left] + row[3 * right:] if top <= y < top + height else row):
            return False
    return True


def cut(shot, place, box):
    """The part of the window with these pixels of the picture."""
    x, y, width, height = box
    left, right = (place[0] + column * place[2] // 320 for column in (x, x + width))
    top, bottom = (place[1] + row * place[3] // 200 for row in (y, y + height))
    rows = [shot.rgb[3 * (row * shot.width + left):3 * (row * shot.width + right)] for row in range(top, bottom)]
    return Shot(right - left, bottom - top, b"".join(rows))


def even(shot, across):
    """Whether each row has groups of so many equal pixels, as the pixels of the game are."""
    step = 3 * across
    return all(shot.rgb[3 * n + c::step] == shot.rgb[c::step] for n in range(1, across) for c in range(3))


def bar_scale(player):
    return max(16, player.size()[1] // 50) / LETTERING


def with_menu(player, chosen):
    """Open the bar and the menu of these settings, click each entry, and close the bar. The game writes the settings file then,
    and on a busy computer that can take seconds."""
    player.key("f1")
    time.sleep(0.3)
    scale = bar_scale(player)
    x, y = MENUS[next(iter(chosen)).split(".")[0]]
    player.click_window(x * scale, y * scale)
    time.sleep(0.3)
    for name, value in chosen.items():
        y, places = ROWS[name]
        scale = bar_scale(player)
        player.click_window(places[value] * scale, y * scale)
        time.sleep(0.3)
    player.settings_file.unlink()
    player.key("f1")
    deadline = time.monotonic() + 30
    while not player.settings_file.exists():
        if time.monotonic() > deadline:
            sys.exit(f"the bar did not close after {words(chosen)}")
        time.sleep(0.1)
    time.sleep(0.5)


def words(chosen):
    return "-".join(f"{name.split('.')[1]}{value}" for name, value in chosen.items())


def check_place(player, picture, file, text):
    """The picture is where the settings say. Returns the size of the window."""
    player.move(*POINTER)
    time.sleep(0.3)
    shot = pixels(player.shot(file))
    place = area(settings(player.settings_file), shot.width, shot.height)
    share = same(sample(shot, place), picture)
    check(share >= SAME, f"{text}: {share:.1%} of the picture is at {place}")
    check(border(shot, place), f"{text}: the border is not black")
    return shot.width, shot.height


def check_scalings(name, player, picture):
    """Each scaling in a wide and in a tall window, which show the picture in different places. Wine takes no size from outside:
    there the screen with square pixels does it."""
    sizes = ((1200, 600), (700, 900))
    if player.wine:
        sizes = (SIZE,)
        with_menu(player, {"window.fullscreen": 1, "window.square": 1})
    for width, height in sizes:
        if not player.wine:
            player.x("windowsize", player.window, width, height)
            time.sleep(1)
        for chosen in ({"window.scaling": 1}, {"window.scaling": 2}, {"window.scaling": 3}, {"window.scaling": 0},
                       {"window.multiple": 2}, {"window.multiple": 0}, {"window.scaling": 1, "window.smooth": 1},
                       {"window.scaling": 0, "window.smooth": 0}):
            text = f"{name}: {words(chosen)} in {width} x {height}"
            with_menu(player, chosen)
            saved = settings(player.settings_file)
            check(all(saved.get(key) == value for key, value in chosen.items()), f"{text}: the settings file has {saved}")
            got = check_place(player, picture, f"{width}x{height}-{words(chosen)}", text)
            check(got == (width, height), f"{text}: the window has {got} pixels")
    if player.wine:
        with_menu(player, {"window.fullscreen": 0, "window.square": 0})


def check_window(name, player, picture):
    """The sizes of the window, square pixels, and full screen. After full screen, gamescope can leave the window as large as
    the screen (a desktop gives its size back), and the menu can set the size again, which it cannot in full screen."""
    for chosen, size in (({"window.size": 2}, (640, 480)), ({"window.size": 0}, (960, 720)), ({"window.square": 1}, (960, 600)),
                         ({"window.square": 0}, (960, 720)), ({"window.fullscreen": 1}, SIZE), ({"window.fullscreen": 0}, None),
                         ({"window.size": 2}, (640, 480)), ({"window.size": 0}, (960, 720))):
        with_menu(player, chosen)
        got = check_place(player, picture, words(chosen), f"{name}: {words(chosen)}")
        check(size in (None, got), f"{name}: {words(chosen)}: the window has {got} pixels, not {size}")


def check_text(name, player):
    """The menu of the port with the text of the game and at the screen's resolution. Returns the first as 320 by 200 pixels."""
    player.click(160, 100)
    time.sleep(3)
    player.move(10, 190)
    time.sleep(0.5)

    def panel(file):
        shot = pixels(player.shot(file))
        place = area(settings(player.settings_file), shot.width, shot.height)
        x, y, width, height = PANEL
        whole = sample(shot, place)
        return cut(shot, place, PANEL), [color for row in range(y, y + height) for color in whole[320 * row + x:][:width]]

    off, picture = panel("text-off")
    check(even(off, 3), f"{name}: the text of the game is not in even pixels")
    if name == "plain":
        return picture
    before = off
    for chosen in ({"text.on": 1}, {"text.lettering": 1}):
        with_menu(player, chosen)
        shown, _ = panel(words(chosen))
        check(not even(shown, 3), f"{name}: {words(chosen)} does not draw the text at the screen's resolution")
        check(shown != before, f"{name}: {words(chosen)} changes nothing")
        count = shown.width * shown.height
        share = sum(shown.rgb[3 * n:][:3] == off.rgb[3 * n:][:3] for n in range(0, count, 7)) / len(range(0, count, 7))
        check(share >= TEXT_SAME, f"{name}: {words(chosen)} changes {1 - share:.1%} of the menu")
        before = shown
    with_menu(player, {"text.on": 0})
    check(panel("text-off-again")[0] == off, f"{name}: the text of the game does not come back")
    return picture


def tone(player):
    """The loudness of the last two seconds of the sound, and the part of it that is the tone. Each note begins the wave anew, so
    the tone is looked for in pieces of 10 ms."""
    time.sleep(3)
    data = player.record.read_bytes()
    end = len(data) // 4 * 4
    sound = array.array("h", data[end - 8 * RATE:end])
    both = [left + right for left, right in zip(sound[::2], sound[1::2])]
    size = RATE // 100
    waves = [[turn(2 * math.pi * TONE * n / RATE) for n in range(size)] for turn in (math.cos, math.sin)]
    power = sum(value * value for value in both)
    found = sum(sum(map(operator.mul, both[at:at + size], wave)) ** 2 for at in range(0, len(both), size) for wave in waves)
    return math.sqrt(power / len(both)), 2 * found / size / max(power, 1)


def check_audio(name, player):
    """The music of the Sound Blaster, of the SoundFont, and of the Sound Blaster again."""
    for chosen in (0, 1, 0):
        with_menu(player, {"audio.music": chosen})
        loudness, part = tone(player)
        check(loudness > 50, f"{name}: music {chosen}: no music ({loudness:.0f})")
        check(part > 0.8 if chosen else part < 0.1, f"{name}: music {chosen}: {part:.1%} of the sound is the tone of the SoundFont")
    saved = settings(player.settings_file)
    check(str(saved.get("audio.soundfont")).endswith("signal.sf2"), f"{name}: the settings file has {saved}")


def check_first_start(player):
    """The screen that asks for the folder: a wrong answer, then the right one, and the game starts."""
    folder, memory = ("Z:" if player.wine else "") + str(player.out / "game"), player.memory() / "game-folder.txt"
    time.sleep(max(3.0, player.began - time.monotonic()))
    asked = pixels(player.shot("ask"))
    for answer in (folder + "/PICS/none", folder):          # each replaces the text in the field
        check(not memory.exists(), f"{player.out.name}: the first start remembers a wrong folder")
        player.x("type", "--delay", 50, answer)
        player.key("enter")
        time.sleep(5)
        check(pixels(player.shot("ask-again" if answer != folder else "ask-done")) != asked,
              f"{player.out.name}: the first start does nothing with {answer}")
    deadline = time.monotonic() + 30
    while not memory.exists():
        if time.monotonic() > deadline:
            sys.exit(f"{player.out.name}: the first start did not take the folder")
        time.sleep(0.1)


def check_build(name):
    """Returns the menu of the port with the text of the game."""
    out = ROOT / "build/play" / name
    binary = ROOT / "build/modern" / name / ("hst.exe" if name == "windows" else "hst")
    search = name != "plain"
    events, _, _ = read(ROOT / "tests/mods/port.txt")
    out.mkdir(parents=True, exist_ok=True)
    (out / "settings.ini").write_text("text.on = 0\naudio.effectsvolume = 0\n" if name != "plain" else "")
    if search:
        first = Player(out, binary, wine=name == "windows", search=True)
        (first.memory() / "game-folder.txt").unlink(missing_ok=True)
        with first as player:
            check_first_start(player)
            check(player.quit() == 0, f"{name}: the first start ended with an error")
        fonts = first.memory() / "soundfonts"
        subprocess.run([sys.executable, ROOT / "tests/mods/synth.py", fonts], check=True)
        for file in fonts.iterdir():
            if file.name != "signal.sf2":
                file.unlink()
    with Player(out, binary, wine=name == "windows", search=search, record=out / "sound.raw") as player:
        play(player, events)
        first = pixels(out / "port.png")
        check(first[:2] == (960, 720) and even(first, 3), f"{name}: the picture is not 960 x 720 in even pixels")
        picture = sample(first, (0, 0, *first[:2]))
        if name != "plain":
            check_scalings(name, player, picture)
            check_window(name, player, picture)
            check_audio(name, player)
        menu = check_text(name, player)
        code = player.quit()
        player.record.unlink()
    check(code == 0, f"{name}: the game ended with {code}")
    print(f"{name}: checked", flush=True)
    return menu


def main():
    names = sys.argv[1:] or ["linux", "windows", "plain"]
    menus = {}
    for name in names:
        for step in (["--fresh", "--preset", name], ["--build", "--preset", name]):
            done = subprocess.run([ROOT / "tools/box", "cmake", *step], cwd=ROOT, capture_output=True, text=True)
            if done.returncode:
                sys.exit(f"cmake {' '.join(step)}:\n{(done.stdout + done.stderr)[-3000:]}")
        menus[name] = check_build(name)
    for name, menu in menus.items():
        check(menu == menus.get("plain", menu), f"{name}: the text of the game is not that of plain")
    print(f"{len(names)} builds, {len(failures)} failures")
    sys.exit(1 if failures else 0)


if __name__ == "__main__":
    main()

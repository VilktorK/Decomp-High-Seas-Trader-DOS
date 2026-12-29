"""The display of every test that opens a window: a visible gamescope on the desktop, at low priority.

    with Display(folder) as display:
        display.launch([program, "--option"], {"NAME": "value"})
        display.x("mousemove", 100, 100)

It runs on the host, not in the container. Its rules:

- Many systems give gamescope the capability cap_sys_nice. With it, gamescope makes realtime queues on the graphics card, and
  those can fault an NVIDIA card (Xid 51), which breaks every graphical program until a reboot. `setpriv --no-new-privs` takes
  the capability away, and gamescope then logs "No CAP_SYS_NICE". Without that line the run fails.
- Gamescope is never headless, and gets no --backend and no --rt. When it opens no window, the run fails: there is no other
  display to fall back to.
- An NVIDIA card must need no recovery before and after the run, and the kernel must log no fault. A fault ends the program
  with 4. Without nvidia-smi there is no such card, and both checks are left out.
- The game runs in a scope of its own and ends before gamescope: SIGTERM, then SIGKILL after 10 seconds. Then SIGKILL goes to
  gamescope, never its own shutdown. When this program dies, the helper inside gamescope does the same.
"""
import fcntl
import json
import os
import re
import secrets
import shutil
import socket
import subprocess
import sys
import time
import xml.etree.ElementTree as ET
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SIZE = (1280, 960)                                          # large enough for every size that the tests give the window
WAIT = 60
NVIDIA = shutil.which("nvidia-smi")


def run(*command, check=True, **options):
    return subprocess.run(list(map(str, command)), check=check, capture_output=True, text=True, timeout=WAIT,
                          start_new_session=True, **options).stdout


def active(unit):
    return run("systemctl", "--user", "is-active", unit, check=False).strip() in ("active", "deactivating")


def signal_scope(unit, name):
    run("systemctl", "--user", "kill", f"--signal={name}", "--kill-whom=all", unit, check=False)


def ended(unit, seconds=10):
    deadline = time.monotonic() + seconds
    while active(unit):
        if time.monotonic() > deadline:
            return False
        time.sleep(0.1)
    return True


def stop(unit):
    """End all processes of a scope."""
    for name in ("TERM", "KILL"):
        if active(unit):
            signal_scope(unit, name)
        if ended(unit):
            return
    sys.exit(f"{unit} survived SIGKILL. Stop it by hand.")


def helper(address, game, display):
    """The program inside gamescope. It reports the display, and when its owner goes away, it ends the game and gamescope."""
    try:
        with socket.socket(socket.AF_UNIX) as connection:
            connection.connect("\0" + address)
            connection.sendall(json.dumps({name: os.environ[name] for name in ("DISPLAY", "XAUTHORITY")
                                           if name in os.environ}).encode() + b"\n")
            while connection.recv(1):
                pass
    finally:
        try:
            stop(game)
        finally:
            signal_scope(display, "KILL")


def check_card():
    if not NVIDIA:
        return
    cards = ET.fromstring(run("nvidia-smi", "-q", "-x")).findall("gpu")
    actions = [card.findtext("gpu_recovery_action") for card in cards]
    if not actions or set(actions) != {"None"}:
        print(f"The graphics card needs a recovery ({actions}). Stop all work on it and reboot.", file=sys.stderr)
        sys.exit(4)


def journal_end():
    if not NVIDIA:
        return None
    return re.search(r"-- cursor: (.+)", run("journalctl", "-k", "-n", "0", "--show-cursor", "--no-pager"))[1]


def check_journal(cursor):
    if not NVIDIA:
        return
    run("journalctl", "--sync")
    faults = [line for line in run("journalctl", "-k", f"--after-cursor={cursor}", "--no-pager").splitlines() if "NVRM: Xid" in line]
    if faults:
        print("\n".join(["The graphics card faulted. Stop all work on it and reboot.", *faults]), file=sys.stderr)
        sys.exit(4)


class Display:
    """One gamescope and one program in it. Use it with `with`."""

    def __init__(self, out):
        self.out = Path(out).resolve()
        name = secrets.token_hex(6)
        self.address = f"hst-gamescope-{name}"
        self.unit, self.game_unit = f"hst-gamescope-{name}.scope", f"hst-game-{name}.scope"
        self.gamescope = self.connection = self.game = self.cursor = None

    def __enter__(self):
        if not os.environ.get("WAYLAND_DISPLAY"):
            sys.exit("There is no desktop here (WAYLAND_DISPLAY). Start this from the desktop, not in the container.")
        self.out.mkdir(parents=True, exist_ok=True)
        self.lock = (ROOT / "build/gamescope.lock").open("w")
        fcntl.flock(self.lock, fcntl.LOCK_EX)               # one at a time
        check_card()
        self.cursor = journal_end()
        try:
            self.open()
        except BaseException:
            self.__exit__()
            raise
        return self

    def open(self):
        log = self.out / "gamescope.log"
        with socket.socket(socket.AF_UNIX) as listener:
            listener.bind("\0" + self.address)
            listener.listen(1)
            listener.settimeout(0.2)
            sizes = [f"-{letter}{number}" for letter, number in zip("whWH", SIZE + SIZE)]
            with log.open("w") as output:
                self.gamescope = subprocess.Popen(
                    ["systemd-run", "--user", "--scope", "--quiet", f"--unit={self.unit}", "--",
                     "setpriv", "--no-new-privs", "gamescope", "--keep-alive", *sizes, "-r60", "--",
                     sys.executable, "-I", "-B", __file__, self.address, self.game_unit, self.unit],
                    stdin=subprocess.DEVNULL, stdout=output, stderr=output, start_new_session=True)
            deadline = time.monotonic() + WAIT
            while self.connection is None:
                if self.gamescope.poll() is not None or time.monotonic() > deadline:
                    sys.exit(f"gamescope opened no display. Read {log}.")
                try:
                    self.connection, _ = listener.accept()
                except TimeoutError:
                    pass
        self.connection.settimeout(WAIT)
        with self.connection.makefile() as reader:
            display = json.loads(reader.readline())
        if "No CAP_SYS_NICE" not in log.read_text(errors="replace"):
            sys.exit(f"gamescope kept its high priority. Read {log}.")
        check_journal(self.cursor)                          # before the game starts
        hidden = ("DISPLAY", "XAUTHORITY", "WAYLAND_DISPLAY", "WAYLAND_SOCKET")
        # Without WAYLAND_DISPLAY, SDL would still find the desktop. On x11 it can only open its window in here.
        self.env = {name: value for name, value in os.environ.items() if name not in hidden} | display | {"SDL_VIDEODRIVER": "x11"}

    def launch(self, command, env, output):
        self.game = subprocess.Popen(["systemd-run", "--user", "--scope", "--quiet", f"--unit={self.game_unit}", "--",
                                      *map(str, command)], cwd=ROOT, env=self.env | env, stdin=subprocess.DEVNULL,
                                     stdout=output, stderr=output, start_new_session=True)
        return self.game

    def x(self, *words, check=True):
        """xdotool on the display of the game."""
        return run("xdotool", *words, check=check, env=self.env)

    def picture(self, window, path):
        run("import", "-window", window, path, env=self.env)

    def __exit__(self, *problem):
        try:
            if self.game is not None:
                stop(self.game_unit)
                self.game.wait(WAIT)
        finally:
            if self.gamescope is not None:
                signal_scope(self.unit, "KILL")             # while its helper lives, so that it never ends by itself
                self.gamescope.wait(WAIT)
                if self.connection is not None:
                    self.connection.close()
            check_journal(self.cursor)
            check_card()
            self.lock.close()


if __name__ == "__main__":
    helper(*sys.argv[1:])

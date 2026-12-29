"""Compile with Watcom for many callers at once.

`compile_c(source, version, flags)` is the only entry. Watcom 9.5b runs in tools/fastcc/loader.c, a small Linux program
that takes the place of Wine (DIRECT), in a sandbox of its own: about 30 times faster, and `--compare` proves that the
object files are equal. All other versions go to one Wine server, which this file is as well. compile_c() starts it when
none runs. The server runs inside
`tools/sandbox.sh --rw build/compile`, so a compiler can write nowhere else. A request is a folder
build/compile/<id>/ with request.json; the answer is response.json and the object file in the same folder.
"""
import concurrent.futures
import csv
import fcntl
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import threading
import time
import uuid
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BOX = ROOT / "build/compile"
HEARTBEAT = BOX / "heartbeat"
WORKERS = 20
IDLE_SECONDS = 1800
DIRECT = {"watcom95b", "watcom100"}             # the versions that tools/fastcc/loader.c runs
LOADER = ROOT / "build/fastcc/loader"
RANK = "a"                                      # tools/permute.py sets "z": its requests wait for all others


def windows(drive, path):
    return f"{drive}:\\" + str(path).replace("/", "\\")


# -- server ----------------------------------------------------------------------------------------------

def checked_compiler(version):
    name = f"toolchain/{version}/BINNT/WCC386.EXE"
    pinned = {}
    with (ROOT / "tools/toolchain-files.tsv").open(newline="") as file:
        for row in csv.reader(file, delimiter="\t"):
            pinned[row[0]] = row[1]
    if name not in pinned or hashlib.sha256((ROOT / name).read_bytes()).hexdigest() != pinned[name]:
        raise SystemExit(f"{name} does not have its pinned SHA-256. Do not run it.")
    return f"T:\\{version}\\BINNT\\WCC386.EXE"


def serve():
    prefix = BOX / "wineprefix"
    environment = dict(os.environ, WINEPREFIX=str(prefix), WINEDEBUG="-all", WINEDLLOVERRIDES="mscoree,mshtml=")
    if not (prefix / "dosdevices/t:").exists():
        subprocess.run(["wineboot", "-i"], env=environment, capture_output=True, timeout=600, check=True)
        os.symlink(ROOT / "toolchain", prefix / "dosdevices/t:")
    if not (prefix / "dosdevices/p:").exists():
        os.symlink(ROOT, prefix / "dosdevices/p:")
    subprocess.run(["wineserver", "-p"], env=environment, check=True)
    # Wine's services start with the first program and keep its output handles open for as long as they run. So the
    # first program writes nowhere, and every later one writes to a file and not to a pipe.
    subprocess.run(["wine", "cmd", "/c", "exit"], env=environment, stdin=subprocess.DEVNULL,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, timeout=600)
    compilers = {}

    def run(job):
        request = json.loads((job / "request.running").read_text())
        version = request["version"]
        try:
            if version not in compilers:
                compilers[version] = checked_compiler(version)
            command = ["wine", compilers[version], windows("P", request["source"]), *request["flags"],
                       "-i=P:\\src\\include", "-i=P:\\src", "-i=P:\\src\\platform", "-fo=out.obj"]
            local = dict(environment, INCLUDE=f"T:\\{version}\\H", WATCOM=f"T:\\{version}")
            for _ in range(3):
                with (job / "output.txt").open("wb") as file:
                    done = subprocess.run(command, cwd=job, env=local, stdin=subprocess.DEVNULL, stdout=file,
                                          stderr=file, timeout=300)
                output = (job / "output.txt").read_bytes().decode("cp437", "replace")
                if done.returncode == 0 or output.strip():
                    break
            answer = {"returncode": done.returncode, "output": output.replace("\r", "")}
        except (Exception, SystemExit) as error:
            answer = {"returncode": -1, "output": str(error)}
        (job / "response.tmp").write_text(json.dumps(answer))
        (job / "response.tmp").rename(job / "response.json")

    last = time.monotonic()
    running = []
    with concurrent.futures.ThreadPoolExecutor(WORKERS) as pool:
        while time.monotonic() - last < IDLE_SECONDS:
            HEARTBEAT.touch()
            # Requests wait in the folder until a worker is free, and a search waits for everything else.
            waiting = sorted(BOX.glob("*/request.json"), key=lambda r: (r.parent.name[0], r.parent.name[1:]))
            for request in waiting[:max(0, WORKERS - len(running))]:
                try:
                    request.rename(request.with_name("request.running"))
                except FileNotFoundError:
                    continue
                running.append(pool.submit(run, request.parent))
            running = [f for f in running if not f.done()]
            if running:
                last = time.monotonic()
            time.sleep(0.02)
    subprocess.run(["wineserver", "-k"], env=environment)


# -- client ----------------------------------------------------------------------------------------------

def alive():
    try:
        return time.time() - HEARTBEAT.stat().st_mtime < 5
    except FileNotFoundError:
        return False


def start():
    BOX.mkdir(parents=True, exist_ok=True)
    with (BOX / "lock").open("w") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        if alive():
            return
        with (BOX / "server.log").open("ab") as log:
            subprocess.Popen([str(ROOT / "tools/sandbox.sh"), "--detach", "--rw", str(BOX), "--", "python3",
                              str(ROOT / "tools/compile_server.py"), "--serve"],
                             cwd=ROOT, stdin=subprocess.DEVNULL, stdout=log, stderr=log, start_new_session=True)
        deadline = time.monotonic() + 700
        while not alive():
            if time.monotonic() > deadline:
                raise SystemExit(f"the compile server did not start: see {BOX / 'server.log'}")
            time.sleep(0.1)


def loader():
    """The loader, built when it is missing or older than its source. The container has no 32-bit C library."""
    source = ROOT / "tools/fastcc/loader.c"
    if not LOADER.exists() or LOADER.stat().st_mtime < source.stat().st_mtime:
        LOADER.parent.mkdir(parents=True, exist_ok=True)
        fresh = LOADER.with_name(f"loader-{os.getpid()}-{threading.get_ident()}")
        subprocess.run(["gcc", "-m32", "-O1", "-march=i686", "-mno-sse", "-ffreestanding", "-fno-builtin", "-fno-pic",
                        "-no-pie", "-fno-stack-protector", "-nostdlib", "-static", "-Wl,-Ttext-segment=0x60000000",
                        "-Wall", "-Wno-unused-function", "-o", str(fresh), str(source)], check=True)
        fresh.replace(LOADER)
    return LOADER


class Direct:
    """One running loader with its compiler. free holds those that wait for work."""
    free, lock = {}, threading.Lock()

    def __init__(self, version):
        checked_compiler(version)
        self.owner = os.getpid()
        self.process = subprocess.Popen(
            [str(ROOT / "tools/sandbox.sh"), "--", str(loader()), f"toolchain/{version}/BINNT/WCC386.EXE", str(ROOT), version],
            cwd=ROOT, stdin=subprocess.PIPE, stdout=subprocess.PIPE)

    @staticmethod
    def command(source, version, flags):
        return " ".join([f"T:\\{version}\\BINNT\\WCC386.EXE", windows("P", source), *flags, "-i=P:\\src\\include",
                         "-i=P:\\src", "-i=P:\\src\\platform", "-fo=out.obj"]).encode("cp437")

    def ask(self, request):
        """(object bytes or None, compiler messages) for one request."""
        watch = threading.Timer(300, self.process.kill)
        watch.start()
        try:
            self.process.stdin.write(request)
            self.process.stdin.flush()
            head = self.process.stdout.readline().split()
            if len(head) != 3:
                raise SystemExit("tools/fastcc/loader.c gave no answer")
            code, said, size = map(int, head)
            output, data = self.process.stdout.read(said), self.process.stdout.read(size)
        finally:
            watch.cancel()
        return data if code == 0 and data else None, output.decode("cp437", "replace").replace("\r", "")

    @classmethod
    def compile(cls, version, request):
        """Ask a compiler that waits for work, or a new one."""
        with cls.lock:
            waiting = [d for d in cls.free.get(version, []) if d.owner == os.getpid()]
            cls.free[version] = waiting
            one = waiting.pop() if waiting else None
        if one is None:
            one = cls(version)
        answer = one.ask(request)
        with cls.lock:
            cls.free.setdefault(version, []).append(one)
        return answer


def compile_c(source, version, flags, direct=True):
    """(object bytes or None, compiler messages). SOURCE is a path inside the project."""
    source = Path(source).resolve().relative_to(ROOT)
    if direct and version in DIRECT and " " not in f"{source}{''.join(flags)}":
        return Direct.compile(version, Direct.command(source, version, flags) + b"\n")
    start()
    job = BOX / f"{RANK}{time.time():.2f}-{uuid.uuid4().hex[:8]}"
    job.mkdir()
    try:
        (job / "request.tmp").write_text(json.dumps({"source": str(source), "version": version, "flags": flags}))
        (job / "request.tmp").rename(job / "request.json")
        deadline = time.monotonic() + 600
        while not (job / "response.json").exists():
            if time.monotonic() > deadline:
                raise SystemExit("the compile server gave no answer in 10 minutes")
            if not alive():
                start()
                if (job / "request.running").exists():
                    (job / "request.running").rename(job / "request.json")
            time.sleep(0.02)
        answer = json.loads((job / "response.json").read_text())
        object_file = job / "out.obj"
        data = object_file.read_bytes() if answer["returncode"] == 0 and object_file.exists() else None
        return data, answer["output"]
    finally:
        shutil.rmtree(job, ignore_errors=True)


def compare(paths):
    """Compile each file with Wine and with the loader. Only the time and the folder of a header may differ."""
    def records(data):
        out, at = [], 0
        while at < len(data):
            size = int.from_bytes(data[at + 1:at + 3], "little")
            record = data[at:at + 2 + size]
            # A header's time and path: a #line name gets the folder of the compile, which is another one each time.
            out.append(record[3:5] + re.split(rb"[\\/]", record[9:])[-1] if record[0] == 0x88 and record[4] == 0xE9 else record)
            at += 3 + size
        return out

    sys.path.insert(0, str(ROOT / "tools"))
    import match
    original, bad = match.Original(), 0

    def one(path):
        found = match.settings_of(original, [int(a, 16) for a in re.findall(r"FUNCTION: HST 0x(\w+)", path.read_text())])
        both = [compile_c(path, found[0], found[1].split(), direct) for direct in (True, False)]
        return path, found[0], all(d for d, _ in both) and records(both[0][0]) == records(both[1][0])

    with concurrent.futures.ThreadPoolExecutor(8) as pool:
        for path, version, equal in pool.map(one, paths):
            bad += not equal
            print(f"{path}: {version} {'equal' if equal else 'DIFFERENT'}")
    sys.exit(bad > 0)


if __name__ == "__main__":
    if sys.argv[1:2] == ["--compare"]:
        compare([Path(p).resolve() for p in sys.argv[2:]])
    if sys.argv[1:] != ["--serve"]:
        sys.exit("usage: compile_server.py --serve (compile_c starts it), or --compare FILE.c...")
    serve()

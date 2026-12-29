"""Writes small SoundFonts of sine waves, for tests/mods/synth.c and tools/check_modern.py.

    tones.sf2    program 0 follows the keys (key 69 has 441 Hz), program 5 sounds an octave higher, the drums always have 3150 Hz
    signal.sf2   every note of every program has 3150 Hz
    version3.sf2 tones.sf2 with the version of an SF3 file
"""
import math
import struct
import sys
from pathlib import Path

RATE = 44100
KEY_ROOT, SAMPLE_MODES, SCALE_TUNING, INSTRUMENT, SAMPLE = 58, 54, 56, 41, 53
END = b"EOP".ljust(20, b"\0")


def chunk(name, content):
    return name + struct.pack("<I", len(content)) + content


def text(name):
    return name.encode().ljust(20, b"\0")


def soundfont(presets, version=2):
    """The file with these presets: (bank, program, Hz of the wave, key that has this pitch, or None when all have it)."""
    samples, headers, instruments, bags, generators = b"", b"", b"", b"", b""
    preset_headers, preset_bags, preset_generators = b"", b"", b""
    for number, (bank, program, pitch, root) in enumerate(presets):
        period = RATE // pitch
        start = len(samples) // 2
        wave = [round(16000 * math.sin(2 * math.pi * n / period)) for n in range(period * (4000 // period))]
        samples += struct.pack(f"<{len(wave)}h", *wave) + bytes(2 * 46)
        name = text(f"{bank}-{program}")
        headers += name + struct.pack("<5IBbHH", start, start + len(wave), start + period, start + len(wave) - period, RATE,
                                      root or 60, 0, 0, 1)
        values = [(SAMPLE_MODES, 1), (SCALE_TUNING, 100 if root else 0), (KEY_ROOT, root or 60), (SAMPLE, number)]
        instruments += name + struct.pack("<H", number)
        bags += struct.pack("<HH", number * len(values), 0)
        generators += b"".join(struct.pack("<HH", *value) for value in values)
        preset_headers += name + struct.pack("<3H3I", program, bank, number, 0, 0, 0)
        preset_bags += struct.pack("<HH", number, 0)
        preset_generators += struct.pack("<HH", INSTRUMENT, number)
    count = len(presets)
    tables = [(b"phdr", preset_headers + END + struct.pack("<3H3I", 0, 0, count, 0, 0, 0)),
              (b"pbag", preset_bags + struct.pack("<HH", count, 0)), (b"pmod", bytes(10)),
              (b"pgen", preset_generators + bytes(4)),
              (b"inst", instruments + END + struct.pack("<H", count)), (b"ibag", bags + struct.pack("<HH", len(generators) // 4, 0)),
              (b"imod", bytes(10)), (b"igen", generators + bytes(4)), (b"shdr", headers + bytes(46))]
    info = chunk(b"isng", b"EMU8000\0") + chunk(b"ifil", struct.pack("<HH", version, 1)) + chunk(b"INAM", b"Test\0\0")
    return chunk(b"RIFF", b"sfbk" + chunk(b"LIST", b"INFO" + info) + chunk(b"LIST", b"sdta" + chunk(b"smpl", samples))
                 + chunk(b"LIST", b"pdta" + b"".join(chunk(*table) for table in tables)))


def write(out):
    tones = [(0, 0, 441, 69), (0, 5, 882, 69), (128, 0, 3150, None)]
    (out / "tones.sf2").write_bytes(soundfont(tones))
    (out / "version3.sf2").write_bytes(soundfont(tones, version=3))
    (out / "synth.c").write_text("No SoundFont.\n")
    (out / "signal.sf2").write_bytes(soundfont([(0, 0, 3150, None), (128, 0, 3150, None)]))


if __name__ == "__main__":
    write(Path(sys.argv[1]))

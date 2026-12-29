# Translation manifest: mixers of HST.EXE (parts p7CF20 and p7EC28)

Scope: every routine, branch, table and constant of `build/evidence/p7CF20/code.asm` and
`build/evidence/p7EC28/code.asm`. The assembly is the truth; `code.c` and the names in `data/symbols/` are hints.

Addresses are LE linear addresses (code object base `0x10000`). A table entry holds the routine's address minus
`0x10000` in the file and the linked address at run time (fixup), so routine address = entry + `0x10000`.

Where the code went:

- `src/sound/mixer/mix.c`: `SoundMix` (the 72 mixer routines, one loop decoded from the flag bits).
- `src/sound/mixer/output.h`: `OutputJob`, `MssOutputBuildBuffer`, `MssClearBuildBuffer`.
- `src/sound/mixer/output.c`: `MssOutputBuildBuffer`, `ConvertFrames`, `PutSample` (the 60 converters), `MssClearBuildBuffer`.
- `tests/sound/mixers.py` (oracle, runs HST.EXE in Unicorn) and `tests/sound/mixers.c` (compares). Result:
  `tools/box tools/check_sound.sh mixers` gives 8612 cases, 0 failed, with GCC and Clang (1800 direct mixer calls, 2048 setups, 4752 conversions, 12 clears).

Test records named in the rows: `R d<flags>-<n>` is a direct call of a mixer routine (1728 cases), and `R d<flags>-full` is one with the build buffer full at the start (72 cases),
`R m<sample mode><sample flags><DIG mode>-<rate>-<output rate>-<volume>-<pan>` is a mix that the original's MssMixSample
set up (2048 cases), `O o<format>-<mode>-<clip>-<slot>-<count>-<size>` is a conversion (528 cases for each of 9 slot sizes, 4752 in all), `C c<bytes>` a clear (12).

## Reading of the flags

Mixer routine `MssMixRoutineTable[128 + f]`, called by `MssMixSample` with `g_mixFlags = f`:

| bit | meaning |
|---|---|
| `0x01` | stereo output (two int32 per output frame), else mono (one) |
| `0x02` | stereo source (two samples per source frame), else mono |
| `0x04` | swapped source channels (only with `0x02`): output channel 0 reads the second source sample |
| `0x08` | 16-bit source (little-endian word), else 8-bit |
| `0x10` | signed source (no `xor 0x8000`), else unsigned 8/16-bit samples |
| `0x20` | resampling: the fraction advances by `g_mixFracStep` and the source by `g_mixSourceStep` (`[0]` or `[1]` on carry) |
| `0x40` | volume table in use: the sample's high byte (16-bit) or byte (8-bit) indexes `edx` tables (`+0` channel 0, `+0x400` channel 1) |

Output routine `MssMixRoutineTable[g]`, called by `MssOutputBuildBuffer` with `g_mixFlags = g`:

| bit | meaning |
|---|---|
| `0x01` | signed output (no `xor 0x8000` on the converted value), else unsigned |
| `0x02` | swapped channels: memory channel 0 gets build channel 1 |
| `0x04` | big-endian 16-bit (only with `0x20`) |
| `0x08` | planar: channel 1 is written to the second pointer `ebx` |
| `0x10` | stereo: two build int32 per frame |
| `0x20` | 16-bit samples (bits 0 to 15 of the int32, after the `xor`), else 8-bit (bits 8 to 15, after the `xor`) |
| `0x40` | clip to `[-32768, 32767]` before the conversion |

`MssOutputBuildBuffer` sets `g = format & 0xF`, plus `0x10` for DIG mode 2 or 3, `0x20` for mode 1 or 3, `0x40`
when the clip field is non-zero. With DIG format bit `0x20` it sets `0x08` and writes to two planes.

## Conditions the original relies on

- `MssMixSample` enters a mixer routine with EAX and EBX zero (`mov eax, 0`, `mov ebx, 0`). The 8-bit sample
  routines write AH or BH and sign-extend AX (`movsx ebp, ax`), so AL must be zero. Among them, the ones with a stereo
  source and stereo output also sign-extend BX, so BL must be zero for those. The 16-bit sample routines load AX or BX
  whole (`mov ax, word ptr [esi]`), so AL and BL do not matter to them. The volume routines (flags with 0x40) write AL,
  and BL for a stereo source, and index their tables with the whole EAX, or with the whole EBX for a stereo source with
  stereo output (`[edx+eax*4]`, `[edx+ebx*4+0x400]`). Bits 8 to 31 of the index register must be zero too. `SoundMix`
  has no such dependency.
- A frame that starts before `g_mixSourceEnd` reads all its bytes: up to three bytes past the end of the sample
  (the check is before each frame, not per byte). `SoundMix` does the same; the caller keeps those bytes readable.
- The mix checks `esi < g_mixSourceEnd` before each frame and `edi < g_mixBufferEnd` after each frame. A mix that
  starts with `edi >= g_mixBufferEnd` still writes one frame in the original. `SoundMix` does the same, with the same
  loop shape, so the original's overrun is reproduced and the caller must leave room for one frame past the build
  buffer. Only a build size of 0 gives this in `MssMixSample`.
- The resampling routines with neither 0x02 nor 0x08 (flags 0x20, 0x21, 0x30, 0x31, 0x60, 0x61) advance the source by
  `sourceStep[0]` plus the carry (`adc esi, [0x98B48]`). The other resampling routines add `sourceStep[carry]`. For the
  first group `MssMixSample` sets `sourceStep[1]` to `sourceStep[0] + 1` (MS15), so both rules agree on every mix the
  original makes. `SoundMix` uses the original's rule for each group, so it does not depend on that.

## Not handled by the original

These inputs are outside what the code handles; the port does not have to match them:

- table entries that are zero (124 of 256): a call to address 0 faults. `MssMixSample` sets only the 72 handled
  mixer flags. `MssOutputBuildBuffer` reaches zero converter entries for 1184 of the 2048 combinations of format (0x00 to
  0xFF), DIG mode (0 to 3) and clip (0 or 1): for example format 0x02 in mono, or format 0x20 with DIG mode 0 (`g = 0x08`)
  or 1 (`g = 0x28`).
- an output count of 0 (`dec ecx; jne` loops 2^32 times). `MssOutputBuildBuffer` converts nothing for count 0.
- a rate step that does not fit 32 bits (`div` raises #DE), and an output rate whose `<< 16` wraps to zero.
- a slot other than 0 or 1 for `MssOutputBuildBuffer`.

## Rows

Columns: row, address, what the original does, where it went. The tests named above check every row that has code.

### Table and tables

| Row | Address | Original | Where it went |
|---|---|---|---|
| T1 | `0x7CF20` | `MssMixRoutineTable`: 256 dwords (1024 bytes). 0-127 output converters, 128-255 mixers. 132 entries are set (60 converters, 72 mixers); 124 are zero. | not copied: `SoundMix` and `MssOutputBuildBuffer` select the routine by the flags (switch on bits, no table) |
| T2 | `0x7D120` | the mixer half of T1 (table + 512): `call [ebp*4 + 0x7D120]` in `MssMixSample`. | `SoundMix`, flags (table index minus 128) |
| T3 | `0x7CF20` (fixups) | the 132 set entries are fixups (off32): the file holds `0x6xxxx`, the run-time value is `0x7xxxx`. | not copied: the linker's job, not code |

### Mixer routines (`MssMixRoutineTable[128 + f]`, 72 set)

Each routine is `mix.c` `SoundMix` with the flags shown; the test records are `R d<f>-*` (direct) and `R m…` (setup).

| Row | Address | f | Flags | Original | Where it went |
|---|---|---|---|---|---|
| M00 | `0x7DF5E` | 0x00 | mono out, 8-bit unsigned | `ah = byte`, `xor 0x8000`, one int32 per frame | `mix.c` `SoundMix`, f = 0x00 |
| M01 | `0x7DF7F` | 0x01 | stereo out, 8-bit unsigned | mono source to both channels | `mix.c` `SoundMix`, f = 0x01 |
| M02 | `0x7DFA3` | 0x02 | stereo src, mono out, 8-bit unsigned | adds the left sample only | `mix.c` `SoundMix`, f = 0x02 |
| M03 | `0x7DFCF` | 0x03 | stereo src, stereo out, 8-bit unsigned | | `mix.c` `SoundMix`, f = 0x03 |
| M06 | `0x7E001` | 0x06 | stereo src swapped, mono out, 8-bit unsigned | adds the second sample | `mix.c` `SoundMix`, f = 0x06 |
| M07 | `0x7E02D` | 0x07 | stereo src swapped, stereo out, 8-bit unsigned | | `mix.c` `SoundMix`, f = 0x07 |
| M08 | `0x7E05F` | 0x08 | mono out, 16-bit unsigned | `ax = word`, `xor 0x8000` | `mix.c` `SoundMix`, f = 0x08 |
| M09 | `0x7E083` | 0x09 | stereo out, 16-bit unsigned | | `mix.c` `SoundMix`, f = 0x09 |
| M0A | `0x7E0AA` | 0x0A | stereo src, mono out, 16-bit unsigned | | `mix.c` `SoundMix`, f = 0x0A |
| M0B | `0x7E0D8` | 0x0B | stereo src, stereo out, 16-bit unsigned | | `mix.c` `SoundMix`, f = 0x0B |
| M0E | `0x7E10C` | 0x0E | stereo src swapped, mono out, 16-bit unsigned | | `mix.c` `SoundMix`, f = 0x0E |
| M0F | `0x7E13A` | 0x0F | stereo src swapped, stereo out, 16-bit unsigned | | `mix.c` `SoundMix`, f = 0x0F |
| M10 | `0x7E16E` | 0x10 | mono out, 8-bit signed | `ah = byte`, no xor | `mix.c` `SoundMix`, f = 0x10 |
| M11 | `0x7E18A` | 0x11 | stereo out, 8-bit signed | | `mix.c` `SoundMix`, f = 0x11 |
| M12 | `0x7E1A9` | 0x12 | stereo src, mono out, 8-bit signed | | `mix.c` `SoundMix`, f = 0x12 |
| M13 | `0x7E1CA` | 0x13 | stereo src, stereo out, 8-bit signed | | `mix.c` `SoundMix`, f = 0x13 |
| M16 | `0x7E1F1` | 0x16 | stereo src swapped, mono out, 8-bit signed | | `mix.c` `SoundMix`, f = 0x16 |
| M17 | `0x7E212` | 0x17 | stereo src swapped, stereo out, 8-bit signed | | `mix.c` `SoundMix`, f = 0x17 |
| M18 | `0x7E239` | 0x18 | mono out, 16-bit signed | | `mix.c` `SoundMix`, f = 0x18 |
| M19 | `0x7E258` | 0x19 | stereo out, 16-bit signed | | `mix.c` `SoundMix`, f = 0x19 |
| M1A | `0x7E27A` | 0x1A | stereo src, mono out, 16-bit signed | | `mix.c` `SoundMix`, f = 0x1A |
| M1B | `0x7E29D` | 0x1B | stereo src, stereo out, 16-bit signed | | `mix.c` `SoundMix`, f = 0x1B |
| M1E | `0x7E2C6` | 0x1E | stereo src swapped, mono out, 16-bit signed | | `mix.c` `SoundMix`, f = 0x1E |
| M1F | `0x7E2E9` | 0x1F | stereo src swapped, stereo out, 16-bit signed | | `mix.c` `SoundMix`, f = 0x1F |
| M20 | `0x7E312` | 0x20 | resample, mono out, 8-bit unsigned | `adc esi, [step0]` (carry) | `mix.c` `SoundMix`, f = 0x20 |
| M21 | `0x7E33E` | 0x21 | resample, stereo out, 8-bit unsigned | | `mix.c` `SoundMix`, f = 0x21 |
| M22 | `0x7E36D` | 0x22 | resample, stereo src, mono out, 8-bit unsigned | `[ebp*4 + step]` (carry) | `mix.c` `SoundMix`, f = 0x22 |
| M23 | `0x7E3A7` | 0x23 | resample, stereo src, stereo out, 8-bit unsigned | | `mix.c` `SoundMix`, f = 0x23 |
| M26 | `0x7E3E7` | 0x26 | resample, stereo src swapped, mono out, 8-bit unsigned | | `mix.c` `SoundMix`, f = 0x26 |
| M27 | `0x7E421` | 0x27 | resample, stereo src swapped, stereo out, 8-bit unsigned | | `mix.c` `SoundMix`, f = 0x27 |
| M28 | `0x7E461` | 0x28 | resample, mono out, 16-bit unsigned | | `mix.c` `SoundMix`, f = 0x28 |
| M29 | `0x7E493` | 0x29 | resample, stereo out, 16-bit unsigned | | `mix.c` `SoundMix`, f = 0x29 |
| M2A | `0x7E4C8` | 0x2A | resample, stereo src, mono out, 16-bit unsigned | | `mix.c` `SoundMix`, f = 0x2A |
| M2B | `0x7E504` | 0x2B | resample, stereo src, stereo out, 16-bit unsigned | | `mix.c` `SoundMix`, f = 0x2B |
| M2E | `0x7E546` | 0x2E | resample, stereo src swapped, mono out, 16-bit unsigned | | `mix.c` `SoundMix`, f = 0x2E |
| M2F | `0x7E582` | 0x2F | resample, stereo src swapped, stereo out, 16-bit unsigned | | `mix.c` `SoundMix`, f = 0x2F |
| M30 | `0x7E5C4` | 0x30 | resample, mono out, 8-bit signed | `adc esi, [step0]` (carry) | `mix.c` `SoundMix`, f = 0x30 |
| M31 | `0x7E5EB` | 0x31 | resample, stereo out, 8-bit signed | | `mix.c` `SoundMix`, f = 0x31 |
| M32 | `0x7E615` | 0x32 | resample, stereo src, mono out, 8-bit signed | | `mix.c` `SoundMix`, f = 0x32 |
| M33 | `0x7E644` | 0x33 | resample, stereo src, stereo out, 8-bit signed | | `mix.c` `SoundMix`, f = 0x33 |
| M36 | `0x7E679` | 0x36 | resample, stereo src swapped, mono out, 8-bit signed | | `mix.c` `SoundMix`, f = 0x36 |
| M37 | `0x7E6A8` | 0x37 | resample, stereo src swapped, stereo out, 8-bit signed | | `mix.c` `SoundMix`, f = 0x37 |
| M38 | `0x7E6DD` | 0x38 | resample, mono out, 16-bit signed | | `mix.c` `SoundMix`, f = 0x38 |
| M39 | `0x7E70A` | 0x39 | resample, stereo out, 16-bit signed | | `mix.c` `SoundMix`, f = 0x39 |
| M3A | `0x7E73A` | 0x3A | resample, stereo src, mono out, 16-bit signed | | `mix.c` `SoundMix`, f = 0x3A |
| M3B | `0x7E76B` | 0x3B | resample, stereo src, stereo out, 16-bit signed | | `mix.c` `SoundMix`, f = 0x3B |
| M3E | `0x7E7A2` | 0x3E | resample, stereo src swapped, mono out, 16-bit signed | | `mix.c` `SoundMix`, f = 0x3E |
| M3F | `0x7E7D3` | 0x3F | resample, stereo src swapped, stereo out, 16-bit signed | | `mix.c` `SoundMix`, f = 0x3F |
| M40 | `0x7E80A` | 0x40 | volume table, mono out, 8-bit | `al = byte`, `[edx + eax*4]` | `mix.c` `SoundMix`, f = 0x40 |
| M41 | `0x7E826` | 0x41 | volume table, stereo out, 8-bit | table 0 for left, table 1 for right | `mix.c` `SoundMix`, f = 0x41 |
| M42 | `0x7E84C` | 0x42 | volume table, stereo src, mono out, 8-bit | | `mix.c` `SoundMix`, f = 0x42 |
| M43 | `0x7E86D` | 0x43 | volume table, stereo src, stereo out, 8-bit | | `mix.c` `SoundMix`, f = 0x43 |
| M46 | `0x7E898` | 0x46 | volume table, stereo src swapped, mono out, 8-bit | | `mix.c` `SoundMix`, f = 0x46 |
| M47 | `0x7E8B9` | 0x47 | volume table, stereo src swapped, stereo out, 8-bit | | `mix.c` `SoundMix`, f = 0x47 |
| M48 | `0x7E8E4` | 0x48 | volume table, mono out, 16-bit (index = high byte) | | `mix.c` `SoundMix`, f = 0x48 |
| M49 | `0x7E903` | 0x49 | volume table, stereo out, 16-bit | | `mix.c` `SoundMix`, f = 0x49 |
| M4A | `0x7E92C` | 0x4A | volume table, stereo src, mono out, 16-bit | | `mix.c` `SoundMix`, f = 0x4A |
| M4B | `0x7E94E` | 0x4B | volume table, stereo src, stereo out, 16-bit | | `mix.c` `SoundMix`, f = 0x4B |
| M4E | `0x7E97A` | 0x4E | volume table, stereo src swapped, mono out, 16-bit | | `mix.c` `SoundMix`, f = 0x4E |
| M4F | `0x7E99C` | 0x4F | volume table, stereo src swapped, stereo out, 16-bit | | `mix.c` `SoundMix`, f = 0x4F |
| M60 | `0x7E9C8` | 0x60 | volume table and resample, mono out, 8-bit | | `mix.c` `SoundMix`, f = 0x60 |
| M61 | `0x7E9EF` | 0x61 | volume table and resample, stereo out, 8-bit | | `mix.c` `SoundMix`, f = 0x61 |
| M62 | `0x7EA20` | 0x62 | volume table and resample, stereo src, mono out, 8-bit | | `mix.c` `SoundMix`, f = 0x62 |
| M63 | `0x7EA4F` | 0x63 | volume table and resample, stereo src, stereo out, 8-bit | | `mix.c` `SoundMix`, f = 0x63 |
| M66 | `0x7EA88` | 0x66 | volume table and resample, stereo src swapped, mono out, 8-bit | | `mix.c` `SoundMix`, f = 0x66 |
| M67 | `0x7EAB7` | 0x67 | volume table and resample, stereo src swapped, stereo out, 8-bit | | `mix.c` `SoundMix`, f = 0x67 |
| M68 | `0x7EAF0` | 0x68 | volume table and resample, mono out, 16-bit | | `mix.c` `SoundMix`, f = 0x68 |
| M69 | `0x7EB1D` | 0x69 | volume table and resample, stereo out, 16-bit | | `mix.c` `SoundMix`, f = 0x69 |
| M6A | `0x7EB54` | 0x6A | volume table and resample, stereo src, mono out, 16-bit | | `mix.c` `SoundMix`, f = 0x6A |
| M6B | `0x7EB84` | 0x6B | volume table and resample, stereo src, stereo out, 16-bit | | `mix.c` `SoundMix`, f = 0x6B |
| M6E | `0x7EBBE` | 0x6E | volume table and resample, stereo src swapped, mono out, 16-bit | | `mix.c` `SoundMix`, f = 0x6E |
| M6F | `0x7EBEE` | 0x6F | volume table and resample, stereo src swapped, stereo out, 16-bit | | `mix.c` `SoundMix`, f = 0x6F |

### Output converters (`MssMixRoutineTable[g]`, 60 set)

Each converter is `output.c` `ConvertFrames` with `PutSample` for the flags shown; the test records are `O o<g>-*`.

| Row | Address | g | Format | Original | Where it went |
|---|---|---|---|---|---|
| O00 | `0x7D320` | 0x00 | unsigned mono 8-bit | `xor 0x8000`, high byte | `output.c` `ConvertFrames`, g = 0x00 |
| O01 | `0x7D331` | 0x01 | signed mono 8-bit | high byte | `output.c` `ConvertFrames`, g = 0x01 |
| O10 | `0x7D33D` | 0x10 | unsigned stereo 8-bit, interleaved | | `output.c` `ConvertFrames`, g = 0x10 |
| O11 | `0x7D35C` | 0x11 | signed stereo 8-bit, interleaved | | `output.c` `ConvertFrames`, g = 0x11 |
| O12 | `0x7D370` | 0x12 | unsigned swapped stereo 8-bit, interleaved | | `output.c` `ConvertFrames`, g = 0x12 |
| O13 | `0x7D38F` | 0x13 | signed swapped stereo 8-bit, interleaved | | `output.c` `ConvertFrames`, g = 0x13 |
| O18 | `0x7D3A3` | 0x18 | unsigned stereo 8-bit, planar | second pointer `ebx` | `output.c` `ConvertFrames`, g = 0x18 |
| O19 | `0x7D3C0` | 0x19 | signed stereo 8-bit, planar | | `output.c` `ConvertFrames`, g = 0x19 |
| O1A | `0x7D3D2` | 0x1A | unsigned swapped stereo 8-bit, planar | | `output.c` `ConvertFrames`, g = 0x1A |
| O1B | `0x7D3EF` | 0x1B | signed swapped stereo 8-bit, planar | | `output.c` `ConvertFrames`, g = 0x1B |
| O20 | `0x7D401` | 0x20 | unsigned mono 16-bit little-endian | `xor 0x8000`, low word | `output.c` `ConvertFrames`, g = 0x20 |
| O21 | `0x7D415` | 0x21 | signed mono 16-bit little-endian | | `output.c` `ConvertFrames`, g = 0x21 |
| O24 | `0x7D424` | 0x24 | unsigned mono 16-bit big-endian | `xchg ah, al` | `output.c` `ConvertFrames`, g = 0x24 |
| O25 | `0x7D43A` | 0x25 | signed mono 16-bit big-endian | | `output.c` `ConvertFrames`, g = 0x25 |
| O30 | `0x7D44B` | 0x30 | unsigned stereo 16-bit, interleaved | | `output.c` `ConvertFrames`, g = 0x30 |
| O31 | `0x7D46C` | 0x31 | signed stereo 16-bit, interleaved | | `output.c` `ConvertFrames`, g = 0x31 |
| O32 | `0x7D482` | 0x32 | unsigned swapped stereo 16-bit, interleaved | | `output.c` `ConvertFrames`, g = 0x32 |
| O33 | `0x7D4A3` | 0x33 | signed swapped stereo 16-bit, interleaved | | `output.c` `ConvertFrames`, g = 0x33 |
| O34 | `0x7D4B9` | 0x34 | unsigned stereo 16-bit big-endian, interleaved | | `output.c` `ConvertFrames`, g = 0x34 |
| O35 | `0x7D4DE` | 0x35 | signed stereo 16-bit big-endian, interleaved | | `output.c` `ConvertFrames`, g = 0x35 |
| O36 | `0x7D4F8` | 0x36 | unsigned swapped stereo 16-bit big-endian, interleaved | | `output.c` `ConvertFrames`, g = 0x36 |
| O37 | `0x7D51D` | 0x37 | signed swapped stereo 16-bit big-endian, interleaved | | `output.c` `ConvertFrames`, g = 0x37 |
| O38 | `0x7D537` | 0x38 | unsigned stereo 16-bit, planar | second pointer `ebx`, `add ebx, 2` | `output.c` `ConvertFrames`, g = 0x38 |
| O39 | `0x7D55A` | 0x39 | signed stereo 16-bit, planar | | `output.c` `ConvertFrames`, g = 0x39 |
| O3A | `0x7D572` | 0x3A | unsigned swapped stereo 16-bit, planar | | `output.c` `ConvertFrames`, g = 0x3A |
| O3B | `0x7D595` | 0x3B | signed swapped stereo 16-bit, planar | | `output.c` `ConvertFrames`, g = 0x3B |
| O3C | `0x7D5AD` | 0x3C | unsigned stereo 16-bit big-endian, planar | | `output.c` `ConvertFrames`, g = 0x3C |
| O3D | `0x7D5D4` | 0x3D | signed stereo 16-bit big-endian, planar | | `output.c` `ConvertFrames`, g = 0x3D |
| O3E | `0x7D5F0` | 0x3E | unsigned swapped stereo 16-bit big-endian, planar | | `output.c` `ConvertFrames`, g = 0x3E |
| O3F | `0x7D617` | 0x3F | signed swapped stereo 16-bit big-endian, planar | | `output.c` `ConvertFrames`, g = 0x3F |
| O40 | `0x7D633` | 0x40 | unsigned mono 8-bit, clipped | `cmp 0x7FFF` / `cmp 0xFFFF8000` | `output.c` `ConvertFrames`, g = 0x40 |
| O41 | `0x7D660` | 0x41 | signed mono 8-bit, clipped | | `output.c` `ConvertFrames`, g = 0x41 |
| O50 | `0x7D688` | 0x50 | unsigned stereo 8-bit, interleaved, clipped | | `output.c` `ConvertFrames`, g = 0x50 |
| O51 | `0x7D6E1` | 0x51 | signed stereo 8-bit, interleaved, clipped | | `output.c` `ConvertFrames`, g = 0x51 |
| O52 | `0x7D72F` | 0x52 | unsigned swapped stereo 8-bit, interleaved, clipped | | `output.c` `ConvertFrames`, g = 0x52 |
| O53 | `0x7D788` | 0x53 | signed swapped stereo 8-bit, interleaved, clipped | | `output.c` `ConvertFrames`, g = 0x53 |
| O58 | `0x7D7D6` | 0x58 | unsigned stereo 8-bit, planar, clipped | | `output.c` `ConvertFrames`, g = 0x58 |
| O59 | `0x7D82D` | 0x59 | signed stereo 8-bit, planar, clipped | | `output.c` `ConvertFrames`, g = 0x59 |
| O5A | `0x7D879` | 0x5A | unsigned swapped stereo 8-bit, planar, clipped | | `output.c` `ConvertFrames`, g = 0x5A |
| O5B | `0x7D8D0` | 0x5B | signed swapped stereo 8-bit, planar, clipped | | `output.c` `ConvertFrames`, g = 0x5B |
| O60 | `0x7D91C` | 0x60 | unsigned mono 16-bit, clipped | | `output.c` `ConvertFrames`, g = 0x60 |
| O61 | `0x7D94C` | 0x61 | signed mono 16-bit, clipped | | `output.c` `ConvertFrames`, g = 0x61 |
| O64 | `0x7D977` | 0x64 | unsigned mono 16-bit big-endian, clipped | | `output.c` `ConvertFrames`, g = 0x64 |
| O65 | `0x7D9A9` | 0x65 | signed mono 16-bit big-endian, clipped | | `output.c` `ConvertFrames`, g = 0x65 |
| O70 | `0x7D9D6` | 0x70 | unsigned stereo 16-bit, interleaved, clipped | | `output.c` `ConvertFrames`, g = 0x70 |
| O71 | `0x7DA31` | 0x71 | signed stereo 16-bit, interleaved, clipped | | `output.c` `ConvertFrames`, g = 0x71 |
| O72 | `0x7DA81` | 0x72 | unsigned swapped stereo 16-bit, interleaved, clipped | | `output.c` `ConvertFrames`, g = 0x72 |
| O73 | `0x7DADC` | 0x73 | signed swapped stereo 16-bit, interleaved, clipped | | `output.c` `ConvertFrames`, g = 0x73 |
| O74 | `0x7DB2C` | 0x74 | unsigned stereo 16-bit big-endian, interleaved, clipped | | `output.c` `ConvertFrames`, g = 0x74 |
| O75 | `0x7DB8B` | 0x75 | signed stereo 16-bit big-endian, interleaved, clipped | | `output.c` `ConvertFrames`, g = 0x75 |
| O76 | `0x7DBDF` | 0x76 | unsigned swapped stereo 16-bit big-endian, interleaved, clipped | | `output.c` `ConvertFrames`, g = 0x76 |
| O77 | `0x7DC3E` | 0x77 | signed swapped stereo 16-bit big-endian, interleaved, clipped | | `output.c` `ConvertFrames`, g = 0x77 |
| O78 | `0x7DC92` | 0x78 | unsigned stereo 16-bit, planar, clipped | | `output.c` `ConvertFrames`, g = 0x78 |
| O79 | `0x7DCEF` | 0x79 | signed stereo 16-bit, planar, clipped | | `output.c` `ConvertFrames`, g = 0x79 |
| O7A | `0x7DD41` | 0x7A | unsigned swapped stereo 16-bit, planar, clipped | | `output.c` `ConvertFrames`, g = 0x7A |
| O7B | `0x7DD9E` | 0x7B | signed swapped stereo 16-bit, planar, clipped | | `output.c` `ConvertFrames`, g = 0x7B |
| O7C | `0x7DDF0` | 0x7C | unsigned stereo 16-bit big-endian, planar, clipped | | `output.c` `ConvertFrames`, g = 0x7C |
| O7D | `0x7DE51` | 0x7D | signed stereo 16-bit big-endian, planar, clipped | | `output.c` `ConvertFrames`, g = 0x7D |
| O7E | `0x7DEA7` | 0x7E | unsigned swapped stereo 16-bit big-endian, planar, clipped | | `output.c` `ConvertFrames`, g = 0x7E |
| O7F | `0x7DF08` | 0x7F | signed swapped stereo 16-bit big-endian, planar, clipped | | `output.c` `ConvertFrames`, g = 0x7F |

### Branches of `MssMixSample` (`0x7EC28`, p7EC28)

The sample is the one argument (`[ebp+8]`), its DIG driver is `[sample]`. This is the sample driver of the Miles
port (`src/miles`); the mixers take the state it sets up in `MixJob`. Rows MS3 to MS17 are not translated here: the
flags and steps are the original's own results, which the `R m…` records feed to `SoundMix`.

| Row | Address | Original | Where it went |
|---|---|---|---|
| MS1 | `0x7EC28`-`0x7EC2F` | prologue, saves ebx, esi, edi, ds, es | not translated: C calling convention |
| MS2 | `0x7EC30`-`0x7EC33` | `ecx = sample`, `edi = sample->dig` | not translated: `src/miles` (caller) |
| MS3 | `0x7EC35`-`0x7EC46` | flags = 0; DIG mode 2 or 3: `|= 0x01` | not translated: `src/miles`; checked by `R m…` |
| MS4 | `0x7EC49`-`0x7EC55` | sample mode 2 or 3: `|= 0x02` | not translated: `src/miles`; checked by `R m…` |
| MS5 | `0x7EC58`-`0x7EC61` | sample mode (field 0x34) 2 or 3, and sample flags (field 0x38) `0x02`: `|= 0x04`; the test sits inside the mode 2/3 branch | not translated: `src/miles`; checked by `R m…` |
| MS6 | `0x7EC64`-`0x7EC70` | sample mode 1 or 3: `|= 0x08` | not translated: `src/miles`; checked by `R m…` |
| MS7 | `0x7EC73`-`0x7EC82` | volume != `0x7F` or pan != `0x40`: `|= 0x40` (skips MS8) | not translated: `src/miles`; checked by `R m…` |
| MS8 | `0x7EC84`-`0x7EC8D` | default volume and pan, sample flags `0x01`: `|= 0x10` | not translated: `src/miles`; checked by `R m…` |
| MS9 | `0x7EC90` | `g_mixFlags = flags` | `MixJob.flags` (caller) |
| MS10 | `0x7EC95`-`0x7ECA7` | rate `<= 0` becomes 1 | not translated: `src/miles`; checked by `R m…` |
| MS11 | `0x7ECA7`-`0x7ECAD` | step = `(rate << 32) / (DIG rate << 16)`, the divisor is 32-bit | not translated: `src/miles`; checked by `R m…` |
| MS12 | `0x7ECAF`-`0x7ECB9` | `d` is `step - 0x10000` as a signed 32-bit value, negated when it is not above zero (`sub`, `jg`, `neg`): the absolute difference below 2^31, and `2^32 - (step - 0x10000)` from 2^31 up (step from `0x80010000`) | not translated: `src/miles`; checked by `R m…` |
| MS13 | `0x7ECBB`-`0x7ECC1` | `d <= g_rateTolerance` (unsigned): no resampling, to MS18 | not translated: `src/miles`; checked by `R m…` |
| MS14 | `0x7ECC3`-`0x7ECCB` | integer part `ebx = step >> 16`; `g_mixFracStep = step << 16` | not translated: `src/miles`; checked by `R m…` |
| MS15 | `0x7ECD0`-`0x7ECE1` | `s0 = int`, `s1 = int + 1`; flags `0x02`: both `<<= 1` | not translated: `src/miles`; checked by `R m…` |
| MS16 | `0x7ECE3`-`0x7ECF1` | flags `0x08`: both `<<= 1` | not translated: `src/miles`; checked by `R m…` |
| MS17 | `0x7ECF3`-`0x7ECFE` | `g_mixSourceStep = s0`, `g_stepIntPlusOneUnk = s1`, `g_mixFlags |= 0x20` | not translated: `src/miles`; checked by `R m…` |
| MS18 | `0x7ED05`-`0x7ED10` | `g_buildBufferStart = dig + 0x50`; `g_mixBufferEnd = start + dig + 0x4C` | `MixJob.build`, `MixJob.buildEnd` (caller) |
| MS19 | `0x7ED15`-`0x7ED33` | per pass: `slot = sample + 0x28`; `g_samplePos = base + cursor`; `g_mixSourceEnd = base + length` | `MixJob.source`, `MixJob.sourceEnd` (caller) |
| MS20 | `0x7ED38`-`0x7ED3F` | `sample + 0x848` (fill callback) non-zero: call it, then MS21 | not translated: `src/miles` |
| MS21 | `0x7ED45`-`0x7ED64` | `esi = g_samplePos`, `edx = sample + 0x48`, `eax = ebx = 0`, `ecx = 0x80000000`, call `[0x7D120 + 4*flags]` | `SoundMix(job)`; `fraction = 0x80000000` set by the caller |
| MS22 | `0x7ED6C`-`0x7ED78` | `sample + 0x18 + 4*slot = esi - base` | `*job->sourceOut` (the caller stores the cursor) |
| MS23 | `0x7ED7C`-`0x7ED82` | `esi < g_mixSourceEnd`: return (MS29) | `SoundMix` loop condition |
| MS24 | `0x7ED84`-`0x7ED8B` | `sample + 0x84C` (end callback) non-zero: call it, then MS25 | not translated: `src/miles` |
| MS25 | `0x7ED91`-`0x7EDA0` | `sample + 0x30` loop counter: 0 goes to MS26, 1 to MS27, else decrement | not translated: `src/miles` (sample state) |
| MS26 | `0x7EDA0`-`0x7EDB7` | cursor of the slot = 0; another pass of MS19 while `edi < g_mixBufferEnd` | not translated: `src/miles` (sample state) |
| MS27 | `0x7EDB9`-`0x7EDD4` | other slot (`slot ^ 1`): pending (`+0x20 + 4*other`) non-zero goes to MS28; else length (`+0x10`) zero, or cursor (`+0x18`) non-zero, returns to MS29; else the slot becomes the other one and goes to MS26 | not translated: `src/miles` (sample state) |
| MS28 | `0x7EDD9`-`0x7EDE7` | `sample + 4 = 2` (finished); `sample + 0x850` non-zero: call it | not translated: `src/miles` (sample state) |
| MS29 | `0x7EDE9`-`0x7EDEF` | epilogue | not translated: C return |
| MS30 | `0x7EDF0`-`0x7EE24` | the three callback trampolines (push sample, call, restore esp) | not translated: `src/miles` (the port calls its own callbacks) |

### Branches of `MssOutputBuildBuffer` (`0x7EE29`, p7EE29)

| Row | Address | Original | Where it went |
|---|---|---|---|
| OB1 | `0x7EE29`-`0x7EE31` | prologue; `ebx = dig` | `MssOutputBuildBuffer(const OutputJob *job, int slot)` |
| OB2 | `0x7EE34`-`0x7EE37` | `eax = dig format & 0xF` | `output.c` `flags = job->format & 0x0F` |
| OB3 | `0x7EE3A`-`0x7EE46` | DIG mode 2 or 3: `|= 0x10` | `output.c` `OUT_STEREO` |
| OB4 | `0x7EE49`-`0x7EE55` | DIG mode 1 or 3: `|= 0x20` | `output.c` `OUT_16BIT` |
| OB5 | `0x7EE58`-`0x7EE5E` | clip field non-zero: `|= 0x40` | `output.c` `OUT_CLIP` |
| OB6 | `0x7EE61` | `g_mixFlags = g` | local `flags` (no global) |
| OB7 | `0x7EE66`-`0x7EE6C` | `esi = [dig + 0x50]` (build), `ecx = [dig + 0x48]` (count) | `job->build`, `job->count` |
| OB8 | `0x7EE6C`-`0x7EE73` | format `0x20` set: to OB11 | `output.c` `if ((job->format & 0x20) != 0)` |
| OB9 | `0x7EE75`-`0x7EE7C` | `edi = [dig + 0x2C + 4*slot]` (DMA slot pointer, a value) | `first = job->dma[slot]` |
| OB10 | `0x7EE7C`-`0x7EE8D` | format `0x08` set: `ebx = edi + size/2` (planar second channel), else OB12 | `second = first + half` when the planar bit is set |
| OB11 | `0x7EE8F`-`0x7EEA6` | two planes: `g_mixFlags |= 0x08`; `edi = [dig + 0x2C] + (size/2)*slot`; `ebx = [dig + 0x2C] + size + (size/2)*slot` | the two-plane branch: `flags |= OUT_PLANAR`, `first`, `second` |
| OB12 | `0x7EEA8`-`0x7EEB4` | `call [MssMixRoutineTable + 4*g_mixFlags]` | `ConvertFrames(flags, …)` |
| OB13 | `0x7EEB9`-`0x7EEBA` | epilogue | C return |

### Branches of `MssClearBuildBuffer` (`0x7EEBB`, p7EE29)

| Row | Address | Original | Where it went |
|---|---|---|---|
| CB1 | `0x7EEBB`-`0x7EEC5` | prologue; `cld`; `es = ds`; `ebx = dig` | `MssClearBuildBuffer(int *build, unsigned int bytes)` |
| CB2 | `0x7EEC6`-`0x7EECC` | `edi = dig + 0x50`, `ecx = dig + 0x4C` (bytes) | `build`, `bytes` (the caller reads them from the DIG driver) |
| CB3 | `0x7EECF`-`0x7EED8` | `eax = 0`; `stosb` for `ecx & 3` bytes | `output.c` byte loop |
| CB4 | `0x7EEDB`-`0x7EEDE` | `stosd` for `ecx >> 2` dwords | `output.c` byte loop (the same bytes, in order) |

### `MssLockMixerMemory` (`0x7EEE7`, p7EEE7)

| Row | Address | Original | Where it went |
|---|---|---|---|
| LM1 | `0x7EEE7`-`0x7EEF6` | `MssLockLinearRange(0x98B30, 0x98B50)`: locks the mixer state | not translated: DOS/4GW memory lock; the port has no locked memory |
| LM2 | `0x7EEFE`-`0x7EF0D` | `MssLockLinearRange(0x7CF20, 0x7EEE7)`: locks the table and the code | not translated: as LM1 |

### Globals

| Row | Address | Name | Use in the mixers | Where it went |
|---|---|---|---|---|
| G1 | `0x98B30` | `g_mixFlags` | routine index: `MixJob.flags` | `SoundMix` `flags` |
| G2 | `0x98B34` | `g_samplePos` | source position in, ESI: `MixJob.source` | `SoundMix` `source` |
| G3 | `0x98B38` | `g_mixSourceEnd` | source end: `MixJob.sourceEnd` | `SoundMix` loop condition |
| G4 | `0x98B3C` | `g_buildBufferStart` | build position in, EDI: `MixJob.build` | `SoundMix` `build` |
| G5 | `0x98B40` | `g_mixBufferEnd` | build end: `MixJob.buildEnd` | `SoundMix` loop condition |
| G6 | `0x98B44` | `g_mixFracStep` | fraction step: `MixJob.fractionStep` | `SoundMix` `fractionStep` |
| G7 | `0x98B48` | `g_mixSourceStep` | source step, no carry: `MixJob.sourceStep[0]` | `SoundMix` `sourceStep[0]` |
| G8 | `0x98B4C` | `g_stepIntPlusOneUnk` | source step, carry: `MixJob.sourceStep[1]` | `SoundMix` `sourceStep[1]` |
| G9 | `0x98B50` | `g_mixStateEndUnk` | only its address is taken (LM1) | not a mixer variable: none |
| G10 | `0xBCA7C` | `g_rateTolerance` | read by MS13 only; the decompiled units never write it (zero in the emulator) | not used by `SoundMix` or the converters: the caller's (MS13) |

### Constants

| Row | Value | Where it appears | Where it went |
|---|---|---|---|
| K1 | `0x8000` | unsigned sources and output: `xor` with bit 15 | `mix.c` `flip`; `output.c` `PutSample` |
| K2 | `0x7FFF`, `0xFFFF8000` | output clip bounds, signed compare | `output.c` `ClampToInt16` (32767, -32768) |
| K3 | `0x80000000` | initial fraction, MS21 | caller (`MixJob.fraction`) |
| K4 | `0x10000` | rate unit, MS12 and MS14 | caller (MS10 to MS17, `src/miles`) |
| K5 | `0x400` | channel 1 offset of the volume table (256 dwords) | `mix.c` `job->volume[out * 256 + index]` |
| K6 | `0x20` | resample flag: mixers and MS17 | `mix.c` `MIX_RESAMPLE`; the caller sets it (MS17) |
| K7 | `0x40`, `0x10`, `0x08`, `0x04`, `0x02`, `0x01` | mixer flag bits (table above) | `mix.c` `MIX_*`; output bits in `output.c` `OUT_*` |
| K8 | `0x200` | `0x7D120 - 0x7CF20`: mixer half of the table | not used: the flags select the routine |

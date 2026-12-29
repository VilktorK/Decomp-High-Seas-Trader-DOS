# FM driver translation: manifest

Source: `original/DRIVERS/SBPRO2.MDI`, the 16-bit real-mode Miles driver (`AIL3MDI`, 16356 bytes) for the Sound
Blaster Pro 2 FM: an OPL3 at base 0x220 (bank 0 at 0x220/0x221, bank 1 at 0x222/0x223; the detection of 0x2A95 also
writes 0x228/0x229, the same chip). Instruments: `original/SAMPLE.OPL`, a directory of 6-byte entries and the
instrument records (size word first; 25 bytes for a four-operator record, 14 for a two-operator record).

All addresses are offsets in the driver file. The driver is loaded as one image (file offset = driver offset), so the
header at 0x0000 is data as well as code. Column `Where` gives the portable name and file (`src/sound/fm/` unless shown).

Verified means: the register writes and the call results of the port equal the original's, in the emulator (Unicorn,
`tests/sound/fm_driver.py`), for the 20 files of `original/MIDI` and for 39 synthetic cases that the files never reach
(section 9). `tools/box tools/check_sound.sh fm_driver` runs both, with GCC and Clang.

Rule of the comparison: for each case, the script runs in the original and in the port; the list of register writes
(with their ticks) and of call results must be the same, item by item.

## 1. Entry and call protocol

| Address | Kind | Name | Description | Where |
|---|---|---|---|---|
| 0x0000 | data | signature | `AIL3MDI` and 0x1A. Checked when the driver image is read | `fm_files.c` `FmReadDriverImage` |
| 0x0008 | constant | version | Word 0x0100 | not used |
| 0x0030 | state | reentry | Nested-call counter: a call while it is nonzero returns at once | not translated: a call completes before the next starts |
| 0x0032 | state | handle | The slot: the BX that every call carries | not translated: the calls are C functions |
| 0x0034 | data | entry | Entry offset of the handler (0x00E2) | not translated: no interrupt vector |
| 0x0036/0x0038 | state | savedVector | Previous vector, chained for codes outside 0x300..0x5FF | not translated |
| 0x00E2 | routine | entry | Handler: AX in 0x300..0x5FF and BX equal to the handle, else chain to the saved vector and return | not translated: each code is a C function (section 2) |
| 0x00E2-0x00E9 | branch | rangeCheck | AX below 0x300 or above 0x5FF: no call, return with AX as given | not translated |
| 0x00EC-0x00F1 | branch | handleCheck | BX differs from the handle: chain | not translated |
| 0x00F4-0x00FA | branch | reentryCheck | Busy: return without a call | not translated |
| 0x0101-0x0120 | routine | saveRegisters | Saves AX..DI in 0x00D6..0x00E0 and sets the result 0xFFFF | not translated: a C call returns its value |
| 0x0126-0x013C | branch | dispatch300 | AX - 0x300 below 7: call table 0x00BA | section 2 (the codes 0x300..0x306) |
| 0x0131-0x013A | branch | dispatch500 | AX - 0x500 below 7 (the second subtraction): call table 0x00C8 | section 2 (the codes 0x500..0x506) |
| 0x0142-0x0161 | routine | restoreRegisters | Loads AX..DI from 0x00D6..0x00E0 and returns | not translated |
| 0x0177-0x0187 | routine | setSegments | Stores CS in the far-pointer words 0x00E, 0x014, 0x212, 0x216 (DriverInit then zeroes 0x014 and 0x212, section 2) | not translated: real-mode pointers |
| 0x0188-0x01E7 | routine | parseHex | Reads a hexadecimal value from the environment value at 0x003A | not translated: no call reaches it |
| 0x01EB-0x020F | routine | waitRetrace | Waits CX vertical retraces (port 0x3DA) | not translated: no call reaches it |
| 0x00BA-0x00D5 | table | dispatchTable300 | Routines of the codes 0x300..0x306 (section 2) | section 2 |
| 0x00C8-0x00D5 | table | dispatchTable500 | Routines of the codes 0x500..0x506 (section 2) | section 2 |
| 0x00D6, 0x00D8..0x00E0 | state | result, savedRegisters | Return value and the arguments of the call | not translated |

Codes: the effective codes are 0x300..0x306 and 0x500..0x506. 0x307..0x4FF and 0x507..0x5FF return 0xFFFF.

The call protocol of the port: each code is a C function that returns its result (the value of AX that the original
leaves). The results of 0x300, 0x301, 0x302, 0x303, 0x500, 0x506 are not part of the port.

## 2. Driver functions (the call codes)

| Address | Code | Name | Description | Where |
|---|---|---|---|---|
| 0x3CC0 | 0x300 | DriverInit | Calls setSegments (0x0177) and SetInfoSegment (CS to 0x0754). Copies the io defaults (0x756, 0x758, 0x75A) to 0x520..0x524 (port 0x0220, 0xFFFF, 0xFFFF). Writes the header words 0x00C = 0x520, 0x010 = 1, 0x012 = 0, 0x014 = 0 and 0x02E = 0xFFFF, and 0x212 = 0 (zeroing the CS that setSegments stored). Writes the info block at 0x210..0x21E (0x210 = 0, 0x212 = 0, 0x214 = 0x538, 0x216 = CS, 0x218 = 0x12, 0x21A = 0x10, 0x21C = 1, 0x21E = 0x0A) and the ".OPL" string at 0x538..0x53C. Returns 1. Clears no state. No routine of the driver reads these header words (section 11) | `FmStart` (the state is zeroed at the image load; the io block is not kept, the port is a constant) |
| 0x3D5F | 0x301 | DriverInfo | Returns the pointers of the info block | not translated: real-mode pointers |
| 0x3D74 | 0x302 | NotSupported | Result 0xFFFF | not translated: no call returns this |
| 0x3D7B | 0x303 | NotSupported | Result 0xFFFF | not translated |
| 0x3D82 | 0x304 | DetectChip | Calls 0x2A95 at the io port (base + 8) and returns its result: 1 when the status reads of 0x2B0C show "no flags" first and "timer 1 expired" last | `FmDetectChip` (`fm_chip.c`), result as the original's |
| 0x3DAE | 0x305 | DriverStart | Sets the port (0x2A14, no state in the port), resets the chip (0x2BD8), empties the heap (0x2F72), result 1. The channels, notes and controllers keep their values from an earlier start | `FmDriverStart` (`fm_synth.c`); `FmStart` calls it |
| 0x3DD9 | 0x306 | DriverShutdown | Resets the chip (0x2BD8), OPL3 mode off (0x2C1F) on every call, closes the file (the handle at 0x548 keeps its value), result 1. The messages are processed afterwards | `FmDriverShutdown` (`fm_synth.c`) |
| 0x3DF4 | 0x500 | NotSupported | Result 0xFFFF | not translated |
| 0x3DFB | 0x501 | OpenTimbreFile | Opens the NUL-terminated name at 0x02A0 (read only, DOS 0x3D00). The name is the caller's: the driver file holds zeros there, and the game's install writes `SAMPLE.OPL`. An empty name (byte 0 at 0x02A0) makes no DOS call: the handle is -1 (0x3E12). A failed open also gives -1. The handle is stored at 0x0548. Result 1 on every path (0x3E18) | `FmOpenTimbreFile` (`fm_files.c`) opens the name that `FmSetTimbreName` wrote; `FmStart` writes `SAMPLE.OPL` and calls it |
| 0x3E1F | 0x502 | ProcessMessages | Reads CX messages from the queue at 0x0320, from its first byte, and sends each one to 0x3AE5. A message is a status and its data bytes; sysex (0xF0, 0xF7) is a variable length and is skipped; the statuses F1..FF and the bytes below 0x80 read two data bytes; C0 and D0 read one. No running status. Result 1 | `FmProcessMessages(queue, length, count)` (`fm_synth.c`); `FmMessage` sends one message |
| 0x3E9B | 0x503 | InstallTimbre | Loads the timbres of the TIMB block at 0x0320 that are not loaded, in block order (section 4, 0x2D1C). Result 1 when none is left (or the block is not a TIMB block); 0 when the file is not open, or a pair is not in the file (the rest of the block is then not loaded) | `FmInstallTimbres(block, length)` (`fm_timbre.c`); the block is the TIMB chunk as the game queues it |
| 0x3F63 | 0x504 | TimbreStatus | CX = bank<<8 \| patch: heap offset + 1 of a loaded timbre, 0 otherwise | `FmTimbreStatus` |
| 0x3F91 | 0x505 | ProtectTimbre | CX = key, DX = flag: sets (DX nonzero) or clears (DX zero) the lock 0x40 of the timbre (key 0xFFFF: all slots). Result 0 (0x3FD6) | `FmSetTimbreLock` (returns 0) |
| 0x3FDD | 0x506 | NotSupported | Result 0xFFFF | not translated |
| 0x3C76 | routine | SetInfoSegment | Stores CS at 0x0754 | not translated |
| 0x3C88, 0x3CAB, 0x2C15, 0x2C2D, 0x2C9F, 0x2CE2, 0x2D11, 0x2D69, 0x2F65, 0x300C | routine | restoreFlags | IRET trampolines that restore the interrupt flag after a push cs / call | not translated: no interrupt flag |
| 0x3C93 | routine | ChannelMessageIrq | The message call with interrupts off | not translated: unreferenced |
| 0x3CB6, 0x3CBB | routine | empty | Empty routines | not translated: unreferenced |

## 3. OPL access

| Address | Kind | Name | Description | Where |
|---|---|---|---|---|
| 0x2A14 | routine | SetPortBase | Port variables for bank 0 and 1 (0x0CC0..0x0CC6) | not translated: `FmWriteBank` takes the register |
| 0x2A35 | routine | WriteOperatorRegister | `(slot, regBase, value)`: register regBase + offset(slot) in chip(slot) | `FmWriteOperator` |
| 0x2A4F | routine | WriteChannelRegister | `(voice, regBase, value)`: register regBase + offset(voice) in chip(voice) | `FmWriteVoice` |
| 0x2A68 | routine | WriteRegister | `(bank, reg, value)`: one write; the delays of the original are not part of the list. Register 4 of bank 0 is the chip's timer control and keeps the timer-1 model (below) | `FmWriteBank` (`fm_chip.c`) |
| 0x2A8D | routine | ReadStatus | Reads the status port. The port has no status register: `ReadStatus` answers 0xC0 while the driver's timer 1 runs (register 4 written 0x01, cleared by a write with 0x80), or the reader that `FmSetStatusReader` sets (a test sets one that reads 0xFF) | `fm_chip.c` (`ReadStatus`, static) |
| 0x2A95 | routine | DetectAtBase8 | Restores the port variables around 0x2B0C (no state in the port) | `FmDetectChip` |
| 0x2ADC | routine | IRET trampoline of 0x2A95 | Restores the interrupt flag after the push cs / call of 0x2A95 (the byte 0xCF is inside "or bh, 0" at 0x2ADB) | not translated: no interrupt flag |
| 0x2AE7 | routine | WriteBank0 | Bank 0 write (register, then value), used by 0x2B0C only | `FmWriteBank` (bank 0) |
| 0x2B0C | routine | DetectTimers | Writes 0x04/0x60, 0x04/0x80, reads the status (first); 0x02/0xFF, 0x04/0x21, then 200 status reads (the wait, the last one kept); 0x04/0x60, 0x04/0x80. Result 1 when the first status has 0xE0 clear and the last has 0xC0 under 0xE0 | `FmDetectChip` |
| 0x2BD8 | routine | ResetChip | 0x105 = 1, 0x104 = 0, 0x139D = 0, regs 1..0xF5 of bank 0 and of bank 1 from the reset tables | `FmResetChip` |
| 0x2C1F | routine | DisableOpl3 | 0x105 = 0 | `FmDisableOpl3` |
| 0x0CC0..0x0CC6 | state | portVariables | Port base and the ports of the two banks | not translated |

## 4. Timbre cache and heap

| Address | Kind | Name | Description | Where |
|---|---|---|---|---|
| 0x2C37 | routine | FindTimbre | `(bank, patch)`: the loaded slot, or -1 | `FmFindTimbre` |
| 0x2C67 | routine | LockTimbre | Sets bit 0x40 of the slot (all slots when the key is 0xFFFF). A lock matters only for eviction | `FmSetTimbreLock(…, 1)` |
| 0x2CAA | routine | UnlockTimbre | Clears bit 0x40 (all slots for 0xFFFF) | `FmSetTimbreLock(…, 0)` |
| 0x2CED | routine | TimbreStatus | Heap offset + 1 of the slot, or 0 | `FmTimbreStatus` |
| 0x2D1C | routine | NextUnloadedTimbre | The first pair of the TIMB block at 0x0320 that is not loaded, as its index, or -1 when all are loaded or the block has no "TIMB" tag. The block's count is the word at +8; pair i is the word at +10 + 2i (patch, then bank). A count of 0 gives -1 here (section 10) | `NextUnloadedTimbre` (`fm_timbre.c`) |
| 0x3E9B | loop | the install loop | Repeats 0x2D1C, the file lookup, the record read and 0x2EA6 until 0x2D1C returns -1 (result 1), or a pair is not in the file or the file is not open (result 0). The original does not check the result of 0x2EA6 | `FmInstallTimbres` |
| 0x2D74 | routine | EvictLeastRecent | Frees the loaded unlocked slot with the smallest stamp: the heap moves down, the channels, the drum map, the slots and the notes that used it follow | `FmEvictLeastRecent` (`fm_timbre.c`) |
| 0x2D74 | branch | evictNone | No candidate: the original returns 0xFFFF, and 0x2EA6 retries forever | `FmEvictLeastRecent` returns 0; `FmLoadTimbre` then returns 0 (section 10) |
| 0x2EA6 | routine | LoadTimbre | Stores a record at the heap end in a free slot, stamps it, copies its size bytes, binds the channels with this program and next bank | `FmLoadTimbre` |
| 0x2EA6 | branch | loadLoaded | The timbre is loaded: only the binding | `FmLoadTimbre` |
| 0x2EA6 | branch | loadNoRecord | Null record: nothing | `FmLoadTimbre` returns 0 |
| 0x2EA6 | branch | loadNoRoom | No free slot or no heap room: evict, then retry (the original retries forever when nothing can be evicted; here it returns 0) | `FmLoadTimbre` |
| 0x2F72 | routine | InitTimbreHeap | Writes the heap base 0x1A14 (0x138C), the heap segment CS (0x138E) and the heap limit 0x1000 (0x1390); heap used 0 (0x1392); the stamp counter 0 (0x0CC8, 0x0CCA); the flags of the 192 timbre slots 0 (0x12CC); for each of the 16 channels: timbre 0xFF (0x191A), notes 0 (0x19CA), program 0xFF (0x193A) and nextBank 0 (0x192A); notes inactive (0x1416, 0..19); voice owners 0xFF (0x19DA, 0..17); the drum map 0xFF (0x194A, 128 keys); round robins 0xFFFF (0x1399, 0x139B); 0x1394, 0x1396 and 0x1398 zero (section 11). The channels keep their controllers and the notes their other fields | `FmInitTimbreHeap` |
| 0x2FA0-0x2FE1 | routine | ClearTables | The table clears of 0x2F72 (the same routine) | `FmInitTimbreHeap` |
| 0x0520-0x0537 | data | ioDefaults | Default io block (port 0x0220 and 0xFFFF words) | not used: the port is not a parameter of the chip |
| 0x0540, 0x0544 | state | queuePointers | Far pointers to the queue (0x0320) and to the pointer | not translated |
| 0x0548 | state | fileHandle | Handle of the instrument file: -1 when not opened. 0x306 closes the file but keeps the value. A read on a closed handle fails | `g_fm.timbreFileOpen` (1 while the handle is open; 0x306 clears it, 0x501 sets it) |
| 0x054A | state | recordBuffer | The 512-byte record read of 0x503 (0x3F1B), kept between calls. A short read copies the bytes the file has and keeps the rest; a record larger than 512 bytes is copied on from the image after the buffer | `g_fmImage + 0x54A` (inside the driver image, as in the original) |
| 0x003A-0x003F | state | directoryEntry | The 6-byte directory entry read by 0x3E9B (0x3EE9) | `g_fmImage + 0x3A`, read by `FmInstallTimbres` |

The file handling of 0x503 in order (section 2): 0x2D1C first (-1 is result 1); then the handle (0x3F55: result 0); then
the seek to 0 and the directory: 6 bytes at a time, the bank byte 0xFF ends (result 0), the key is compared; then the seek
to the record (a failed seek is result 0), the 512-byte read and 0x2EA6.

## 5. Notes, voices and channel messages

| Address | Kind | Name | Description | Where |
|---|---|---|---|---|
| 0x3AE5 | routine | ChannelMessage | Dispatch on the status high nibble (section 5.1) | `FmChannelMessage` (`fm_channel.c`) |
| 0x3AAF | routine | ReleaseSustained | Note-off of the waiting notes of a channel, with their pitch keys | `FmReleaseSustained` |
| 0x395D | routine | NoteOff | `(channel, key)`: sounding notes of the key end, or wait for the pedal (or only the flag, mode 2). The pedal test is a signed compare | `FmNoteOff` |
| 0x39C0 | routine | NoteOn | `(channel, key, velocity)`: timbre (channel 9: the drum map, bank 0x7F), note record, start, voice | `FmNoteOn` |
| 0x37AE | routine | StartMelodicNote | Four-operator note (record size 0x19): the simple note, then the secondary voice's bytes | `FmStartMelodicNote` |
| 0x3882 | routine | StartSimpleNote | Two-operator note (record size 0x0E): the bytes of the two operators | `FmStartSimpleNote` |
| 0x3016 | routine | AllocateVoice | Mode 3: a percussion pair (0, 1, 2, 9, 10, 11) with both owners free; others: round robin | `FmAllocateVoice` |
| 0x3016 | branch | allocRoundRobin | The next free voice after the last one used | `FmAllocateVoice` |
| 0x3016 | branch | allocPercussion | A free pair of the percussion voices | `FmAllocateVoice` |
| 0x3687 | routine | StealVoice | Gives a voice to a note that has none. The steal key of each sounding note is its priority (0x166E) less its channel's note count (0 at least), or 0xFFFF when the channel's bank (0x190A) is 0x40 or more as a signed byte (`jge` at 0x36B4: banks 0x40..0x7F; banks 0x80..0xFF are negative and keep the priority). The note with no voice and the largest key takes the voice of the note with the smallest key (for a mode 3 target, the four-operator note with the smallest key, which is kept as [bp-8] over the passes of the call). For a mode 3 target the partner of the victim's voice is released first (table 0x0C6A, read by the victim's note index). The target takes the victim's voice as it is read after that release: when the victim is its own partner, the voice is 0xFF, and the owners are written at owner[0xFF] and owner[0x102], which are heap bytes 0xC5 and 0xC8 | `FmStealVoice` |
| 0x30B8 | routine | ReleaseVoice | Clears the key-on bit, updates the note, frees the voice(s) and the channel's count; mode 0 and 3 stop | `FmReleaseVoice` |
| 0x3115 | routine | UpdateNote | Writes the registers of the note's dirty groups (section 5.2) | `FmUpdateNote` (`fm_note.c`) |
| 0x3115 | branch | updateNoVoice | Voice 0xFF: return | `FmUpdateNote` |
| 0x3115 | branch | updateMode3 | Mode 3: the secondary pass (voice + 3, set 1), then the voice (set 0) | `FmUpdateNote` |
| 0x3115 | branch | updateFourOpOn | The four-operator bit goes on: register 0x104 | `FmUpdateNote` |
| 0x3115 | branch | updateFourOpOff | The bit goes off: register 0x104, then the partner's 0x80 and 0xB0 | `FmUpdateNote` |
| 0x3115 | branch | updateKeyOff | Pitch group with the key-on bit clear: 0xB0 without key-on | `UpdateNotePass` |
| 0x3115 | branch | updateKeyOn | Pitch group with key-on: 0xA0 and 0xB0 from the pitch | `UpdateNotePass` / `PitchWord` |
| 0x3115 | branch | updateMode2 | Mode 2 (0x16E6 word): never set by any path, so not translated | not translated |
| 0x3115 | block | levelBlock (0x40) | Level: attenuation, scaled by the level scale when the feedback byte's bit is set | `UpdateNotePass`, `LevelScale` |
| 0x3115 | block | modulationBlock (0x80) | Register 0x20, with the vibrato bit when the modulation is 0x40 or more as a signed byte | `UpdateNotePass` |
| 0x3115 | block | envelopeBlock (0x20) | Registers 0x60 and 0x80 of both operators | `UpdateNotePass` |
| 0x3115 | block | waveBlock (0x10) | Register 0xE0 of both operators | `UpdateNotePass` |
| 0x3509 | block | feedbackBlock (0x08) | Register 0xC0: feedback, connection, pan (an unsigned compare: pan 0x1B or less clears 0x10, 0x64 or more clears 0x20) | `UpdateNotePass` |
| 0x3553 | block | pitchBlock (0x01) | Registers 0xA0 and 0xB0; the pitch (bend, transposition, octave table, frequency table) | `UpdateNotePass`, `PitchWord` |
| 0x35A0-0x3637 | block | pitchTable | Index: pitch key + transposition - 12 in 0..95; value = (bend + index*256 + 8) >> 4 in 0..1535; frequency row = value >> 4 % 12, column = value & 15; block = octave - 1, +1 for a negative word, halved for block -1. The bend is (high << 7 \| low) - 0x2000, arithmetic shift 5, times the data entry (16 bits) | `PitchWord` |
| 0x3132-0x3155 | block | levelScale | Volume times expression, then the velocity level; each step rounds as the original does, the doubling is a 16-bit shift | `LevelScale` |
| 0x3AE5 | branch | msgNoteOff | Status 0x80: `FmNoteOff` | `FmChannelMessage` |
| 0x3AE5 | branch | msgNoteOn | Status 0x90: velocity 0 is `FmNoteOff`, else `FmNoteOn` | `FmChannelMessage` |
| 0x3AE5 | branch | msgControl | Status 0xB0: section 5.3 | `ControlChange` |
| 0x3AE5 | branch | msgProgram | Status 0xC0: program, and the timbre of the channel's next bank (0x192A, set by controller 0x72) with the program | `FmChannelMessage` |
| 0x3AE5 | branch | msgPitch | Status 0xE0: bend bytes, dirty 0x01 for the channel's notes | `FmChannelMessage` |
| 0x3AE5 | branch | msgOther | Other statuses (0xA0, 0xD0, F-statuses and the bytes below 0x80): nothing | `FmChannelMessage` |

### 5.1 The dispatch (0x3AE5)

The status high nibble picks the handler and the low nibble is the channel. Data 1 is the byte after the status, data 2
the one after that (0 for 0xC0 and 0xD0). Every status reaches the dispatch: the queue (0x3E1F) sends each message,
statuses included, and the dispatch does nothing for the ones it has no branch for.

### 5.2 Dirty bits of a note (byte 0x14CA)

Set by allocation (0xF9, AllocateVoice), by steal (0xF9), by note start (0xF9, StartSimpleNote), by controllers (0x80
modulation, 0x40 volume and expression, 0x08 pan, 0xC1 reset, 0x01 pitch bend and release) and by ReleaseVoice (0x01).
`UpdateNote` clears each bit it writes, in the order 0x80, 0x40, 0x20, 0x10, 0x08, 0x01.

### 5.3 Controllers (0x3AE5, status 0xB0)

The data bytes are compared as they are: the compares of the controllers with 0x40 are signed (`jl`, `jge`), so a value
of 0x80 and up is below 0x40 and no hold. The port uses `FM_SIGNED8` for them.

| Controller | Address | Action | Where |
|---|---|---|---|
| 0x72 | 0x3B95 | nextBank of the channel | `ControlChange` |
| 0x70 | 0x3B9B | bank of the channel, a plain store. StealVoice reads it as a signed byte: 0x40..0x7F steal last; 0x80..0xFF are negative and keep the priority key (0x3687) | `ControlChange` |
| 0x71 | 0x3B60 | lock bit 0x40 of the channel's timbre: a signed value 0x40 or more sets it, below clears it. No timbre: no change | `ControlChange` |
| 0x01 | 0x3BA1 | modulation, dirty 0x80; the vibrato of the 0x20 registers is on when the value is 0x40 or more (signed) | `ControlChange`, `UpdateNotePass` |
| 0x07 | 0x3BAB | volume, dirty 0x40 | `ControlChange` |
| 0x0B | 0x3BB5 | expression, dirty 0x40 | `ControlChange` |
| 0x0A | 0x3BBD | pan, dirty 0x08 | `ControlChange` |
| 0x40 | 0x3C0E | sustain: stored; a signed value below 0x40 releases the waiting notes (0x3AAF) | `ControlChange` |
| 0x79 | 0x3C51 | reset: sustain 0 and the waiting notes released (0x3AAF), modulation 0, expression 0x7F, bend 0 (centre 0x40 high), dirty 0xC1. Data entry and volume are kept | `ResetControllers` |
| 0x7B | 0x3C2B | NoteOff(channel, pitch key) for each note of the channel with active 1 (a pedal holds them, as NoteOff does) | `ControlChange` |
| 0x06 | 0x3C24 | data entry: stored; the bend term of the pitch uses it | `ControlChange` |

Any other controller (0x74 and 0x75 among them) does nothing (0x3B3D).

## 6. Tables of the driver file

| Address | Size | Name | Contents | Where |
|---|---|---|---|---|
| 0x074A | 2 | infoRate | 200 (service rate of the Miles driver) | not used |
| 0x074E | 4 | infoExt | `OPL` and NUL: extension of the timbre file | not used (the name is fixed) |
| 0x0752, 0x0756, 0x0758, 0x075A | words | infoWords | Product string offset, default port 0x0220, 0xFFFF words | not used |
| 0x0760 | 48 | infoString | `Creative Labs Sound Blaster Pro(TM) FM Sound` | not used |
| 0x078E | 384 | frequencyTable | 12 rows of 16 signed words (the f-number of the semitone row and the fine column). Row 6 holds two negative words, rows 7 to 11 are all negative | `g_fmFrequency` (read by `FmLoadTables`) |
| 0x090E | 96 | octaveTable | index / 12 | `FmOctaveOf` (computed; verified by the test) |
| 0x096E | 96 | semitoneTable | index % 12 | `FmSemitoneOf` (computed; verified) |
| 0x09C2 | 512 | resetBank1 | Reset value of bank 1 register r at 0x0AC2 + r | `g_fmResetBank1` (read) |
| 0x09CD | 256 | resetBank0 | Reset value of bank 0 register r at 0x09CD + r | `g_fmResetBank0` (read) |
| 0x0BB8 | 32 | velocityLevel | Level of velocity >> 3, by the index of the 32 bytes: 0x52 + 3 * index for 0..15 (computed); the bytes 16..31 (0x0BC8..0x0BD7) are read for velocities 128 and up (not a MIDI value) | `FmVelocityLevel` (computed 0..15, read 16..31); the 0..15 part is verified |
| 0x0BC8 | 18 | operatorOne | First operator slot of a voice: the primary pass reads it at the voice (0x3300), the secondary pass at voice + 3 (0x321D). Indices 18 to 20 (a mode 3 note on voice 15 to 17, only through the undefined path of section 10) read 0x0BDA..0x0BDC, the start of operatorTwo, as the original does | `g_fmOperatorOp1` (read: 24 bytes of the image, so those indices read as the original reads them) |
| 0x0BDA | 18 | operatorTwo | Second operator slot of a voice: the primary pass reads it at the voice (0x3307), the secondary pass at voice + 3 (0x3224). Indices 18 to 20 read 0x0BEC..0x0BEE (operatorOffset), as the original does | `g_fmOperatorOp2` (read: 24 bytes of the image) |
| 0x0BEC | 36 | operatorOffset | Register offset of operator slot 0..35: 8 * (slot % 18 / 6) + slot % 6 | `FmOperatorOffset` (computed; verified) |
| 0x0C10 | 36 | operatorChip | Chip of operator slot: slot / 18 | `FmOperatorChip` (computed; verified) |
| 0x0C34 | 27 | voiceOffset | Channel offset: voice % 9 for voices 0..17 (the secondary voices 18..20 read 0); indices used 0..20 | `FmVoiceOffset` (computed; verified for 0..20) |
| 0x0C46 | 27 | voiceChip | Chip: 1 for voices 9..20, 0 otherwise; indices used 0..20 | `FmVoiceChip` (computed; verified for 0..20) |
| 0x0C58 | 18 | fourOpVoice | 1 for voices 0, 1, 2, 9, 10, 11 (the voices that start a four-operator pair) | `g_fmFourOpVoice` (read); used by StealVoice |
| 0x0C6A | 18 | partnerVoice | Partner voice of a pair: 3, 4, 5, 0, 1, 2, FF, FF, FF, 12, 13, 14, 9, 10, 11, FF, FF, FF. StealVoice reads it by note index | `g_fmPartnerVoice` (read); `FmPartnerVoiceAt` for note indices |
| 0x0C7C | 18 | partnerSlot1 | Operator slot of the partner, first operator | `g_fmPartnerSlot1` (read) |
| 0x0C8E | 18 | partnerSlot2 | Operator slot of the partner, second operator | `g_fmPartnerSlot2` (read) |
| 0x0CA0 | 18 | fourOpBits | Register 0x104 bit of the voice: 1, 2, 4, 1, 2, 4 for voices 0..5; 0 for 6..8; 8, 16, 32, 8, 16, 32 for 9..14; 0 for 15..17 | `g_fmFourOpBits` (read) |
| 0x0CB2 | 6 | percussionVoices | The voices of a mode 3 note, in order: 0, 1, 2, 9, 10, 11 | `g_fmPercussionVoice` (read) |
| 0x0CB8 | 4 | feedbackOne | Feedback byte of set 0 by the flags (0..3) | `g_fmLevelTable1` (read) |
| 0x0CBC | 4 | feedbackTwo | Feedback byte of set 1 by the flags | `g_fmLevelTable2` (read) |
| 0x0A8A | 2 | resetBank0 entries 0xBD and 0xBE | The bytes C0 and 00: the reset values of bank 0 registers 0xBD and 0xBE (0x09CD + r, inside resetBank0). ResetChip writes them, as its loop runs over registers 1..0xF5 | `g_fmResetBank0[0xBD]`, `g_fmResetBank0[0xBE]` (read) |

## 7. Constants

| Address | Value | Name | Meaning | Where |
|---|---|---|---|---|
| 0x0C0 | 192 | FM_TIMBRES | Timbre slots | `fm_driver.h` |
| 0x014 | 20 | FM_NOTES | Note records | `fm_driver.h` |
| 0x012 | 18 | FM_VOICES | Voices (bank 0: 0..8, bank 1: 9..17) | `fm_driver.h` |
| 0x010 | 16 | FM_CHANNELS | MIDI channels | `fm_driver.h` |
| 0x1000 | 4096 | FM_HEAP_SIZE | Heap limit (0x1390) | `fm_driver.h` |
| 0x1A14 | heap | heap base | The heap starts at 0x1A14 (0x138C); the steal key words end at 0x1A13 | `FmHeapAt(offset)`: offset 0x3A of `FmDriver.memory`, the block that also holds the owners and the steal keys (section 8) |
| 0x007F | - | FM_DRUM_BANK | Bank of the drum timbres | `fm_driver.h` |
| 0x0009 | - | FM_DRUM_CHANNEL | Channel 9 (index 9): drums | `fm_driver.h` |
| 0x00FF | - | FM_NONE | Empty value (voice, timbre, owner) | `fm_driver.h` |
| 0x00F9 | - | DIRTY_ALL | Dirty bits of a new note | `fm_note.c` |
| 0x0020 | - | KEY_ON | Key-on bit of the key state | `fm_note.c` |
| 0x0019, 0x000E | - | RECORD_MELODIC, RECORD_SIMPLE | Record sizes of the two note forms | `fm_note.c` |
| 0x0080 | - | DIRTY_MODULATION etc. | Dirty bits 0x80, 0x40, 0x20, 0x10, 0x08, 0x01 | `fm_note.c` |

## 8. State (by address, with the port name)

Per note record (20, byte arrays unless noted): 0x1416 `active`, 0x142A `mode`, 0x143E `voice`, 0x1452 `channel`,
0x147A `key`, 0x1466 `pitchKey`, 0x148E `transpose`, 0x14A2 `level`, 0x14B6 `pendingOff`, 0x14CA `dirty`, 0x14DE
`keyByte`, 0x14F2 `bits`, 0x1506 `flags`, 0x15BA and 0x1876 `feedback`, the operator bytes at 0x151A..0x15A6 (set 0),
0x1542 and 0x1556 (the register 0x20 bytes of set 0), 0x1736 and 0x174A (the register 0x20 bytes of set 1), and
0x170E..0x179A (the rest of set 1), the words 0x139E `instrument`, 0x13EE `sustain`, 0x166E `priority` (all in
`FmNote`). The steal key of each note is the word at 0x19EC + 2 × note, in the block below.

Per channel (16): 0x188A `dataEntry`, 0x189A `volume`, 0x18AA `pan`, 0x18BA `bendLow`, 0x18CA `bendHigh`, 0x18DA
`expression`, 0x18EA `modulation`, 0x18FA `sustain`, 0x190A `bank`, 0x191A `timbre`, 0x192A `nextBank`, 0x193A
`program`, 0x19CA `notes` (`FmChannel`).

Per voice (18 and 3 more): 0x19DA `owner[voice]`. The second voice of a mode 3 note is marked at 0x19DD, which is
`owner[voice + 3]`: the two tables overlap in the original. The port keeps the data from 0x19DA to the end of the heap in
one byte block, `FmDriver.memory`: `FmOwner(voice)` is the byte at `voice`, `FmSecondOwner(voice)` the byte at `voice + 3`,
the steal key of note n the 16-bit word at 0x12 + 2n (0x19EC + 2n, low byte first), and the heap at 0x3A (0x1A14). The
overlaps are the original's: owner[18..20] are the steal keys' bytes, and owner[0xFF] and owner[0x102] are the heap
bytes 0xC5 and 0xC8 (section 10). Also 0x1399 `voiceRoundRobin`, 0x139B `percussionRoundRobin`, 0x139D `fourOpShadow`
(the last value of register 0x104), 0x194A `drumMap` (128 keys to timbre slots).

Per note word arrays (20 words each, one per note; the original reads them as `[bx + si + disp]`, with bx = 2 * note). Each holds a value shifted for the register it feeds (UpdateNote shifts it back):
- Set 0 (StartSimpleNote, 0x3882): 0x15CE `regE0`: high byte operator 0 (record byte 7), low byte operator 1 (record byte 0x0D). 0x161E and 0x15F6: the low nibble of the register 0x20 of operator 0 (record byte 3) and operator 1 (record byte 9), in bits 12..15; the high nibble is the byte at 0x1542 and 0x1556. 0x1646: the feedback nibble, record byte 8 and 0x0F, in bits 12..15 (UpdateNote takes bits 13..15 as the feedback). 0x16BE and 0x1696: the total level of operator 0 (record byte 4) and operator 1 (byte 0x0A), as (NOT byte AND 0x3F) in bits 10..15.
- Set 1 (StartMelodicNote, 0x37AE, the secondary voice): 0x17AE `regE0`: high byte record byte 0x12, low byte byte 0x18. 0x17FE and 0x17D6: the low nibble of the register 0x20 of operator 0 (byte 0x0E) and operator 1 (byte 0x14), in bits 12..15. 0x184E and 0x1826: the total level of operator 0 (byte 0x0F) and operator 1 (byte 0x15), in bits 10..15. Set 1 has no feedback word: its feedback is the byte at 0x1876.
- 0x13C6 (one word per note): the segment of the note's record. NoteOn (0x3A70) stores DS, and the note routines load it; with 0x139E (the offset) it is the record's far pointer.

Per timbre slot (192): 0x12CC `flags` (0x80 loaded, 0x40 locked), 0x114C `bank`, 0x120C `patch`, 0xCCC/0xE4C `stamp`
(32 bits), 0xFCC `heapOffset` (`FmTimbre`).

Globals: 0x0CC8/0x0CCA stamp counter (`stampCounter`), 0x1392 heap used (`heapUsed`), 0x1390 limit. The heap's far pointer is 0x138C (offset, 0x1A14) and 0x138E (segment, CS), written by 0x2F72.

Words the original writes and nothing reads: 0x1394 and 0x1396 (words) and 0x1398 (a byte), zeroed by 0x2F72. No behaviour depends on them,
so the port has no field for them.

Port-only state (not in the original's memory map): `timer1` (the chip's timer 1, the model of the status register),
`loaded` (the driver image was read: the tables are valid), `started` (0x305 has run: the messages are processed; 0x306
does not clear it), `timbreFileOpen` (the handle at 0x548 is valid and open).

## 9. Coverage and verification

* `tests/sound/fm_driver.py` runs the original in the emulator and writes, for each case, the script (`<name>.script`)
  and the expected output (`<name>.expect`: the register writes and the results of the calls, in order, with their
  ticks). `tests/sound/fm_driver.c` runs the same script through the port and compares. The cases are listed in
  `cases.txt`: 20 MIDI files and 39 synthetic cases. Both GCC and Clang pass: 59 cases, 65 checks. The `heap` command
  compares timbre heap bytes (the `H` lines), so the bytes that StealVoice writes are compared too.
* The MIDI files: the install, the timbre block of each file (as one 0x503 call with its pairs), and every channel
  message through the queue (0x502), at its tick.
* The synthetic cases (what the files never send), each with a reason in `fm_driver.py`:
  - pitch bend 0xE0, with and without data entry (controller 6), with extreme and out-of-range (0x80 and up) bytes;
  - sustain (controller 64): hold, release, the pedal values 0x3F, 0x40, 0x7F, 0x80 and 0xC0;
  - reset (controller 0x79), modulation (1, with values 0x40 and 0x80), expression (11), volume (7), pan (10), including
    values 0x80 and 0xFF;
  - bank (0x70), next bank (0x72) and program changes to other banks, lock (0x71, with 0x80: a signed value that unlocks);
    unknown controllers (0x10, 0x20, 0x50, 0x74, 0x75, 0x7C, 0x7E, 0x06, 0x26, 0x65);
  - all notes off (0x7B) with and without the pedal;
  - velocity 0 (a note-off), velocities 1, 0x7F, 0x80, 0xFF; note keys 0x80 and up on a melodic channel;
  - multi-pair TIMB blocks (5 and 7 pairs); a block with a pair the file does not have (the block stops, result 0); a
    block whose pairs are already loaded (result 1); a timbre loaded after its program change (the binding of 0x2EA6);
  - a second start (0x305) with the controllers kept and the timbres unloaded;
  - messages after a shutdown (0x306); a block after a shutdown (loaded: 1; reopened: loads); a block after a
    shutdown whose timbre is not loaded and whose directory entry is the last one read (the seek fails: 0);
  - the steal key of a bank with the sign bit set (0x80: the priority key; syn_steal_signed_bank), and the name at 0x02A0 for 0x501: empty, missing from the folder, and written again (syn_open_name);
  - the partner self-release of StealVoice and the passes after it (syn_steal_self_release, below);
  - SAMPLE.OPL missing (install still resets and detects; block 0; open 1); a chip that does not answer the status
    register (detection 0);
  - queues: several messages with mixed statuses (F1, F8, D0, A0, C0 with one data byte, sysex), sysex with a
    two-byte length, a status byte that is data (no running status), a count that stops before the bytes end,
    count 0;
  - status 0x504 (heap offsets, unloaded: 0) and lock 0x505 (one timbre, all slots);
  - eviction: the heap of 4096 bytes fills with 600-byte records (a second file, `game big`); the least recent unlocked
    record goes first (locked records stay); a note on an evicted timbre ends with its key-off write; the channel loses
    the timbre; the protection of a timbre by 0x71 is seen in what is evicted;
  - a record the file cuts short (25 claimed, 20 in the file): the last 5 bytes are the previous read's, as in the
    original;
  - messages through FmMessage (one message, status 0xC0 with a second byte that is ignored).
* The shipped files contain 1708 bytes of timbre records (111 records, 14 or 25 bytes each) in a heap of 4096 bytes:
  no eviction happens with SAMPLE.OPL. The eviction cases use their own SAMPLE.OPL (`big_timbre_file`).
* Voice stealing: the oracle counts 61 calls of StealVoice (0x3687) in the 20 files (a code hook on the entry). All 61
  are for a mode 3 target, and each has a four-operator note sounding (the mode-3 branch at 0x3739 with no such note is
  not reached; section 10). The self-release path (0x3743..0x3766) is not in the files. `syn_steal_self_release` reaches
  it: a mode 3 target on channel 2 steals from note 3, a two-operator note on voice 0 whose partner (table 0x0C6A at note
  3) is voice 0 itself. The partner release frees the victim, the target gets voice 0xFF, and the owners are written at
  owner[0xFF] and owner[0x102] (heap bytes 0xC5 and 0xC8). The call runs 14 passes, and each pass keeps the victim of the
  first ([bp-8]). A note on patch 13 (heap offset 193) after the steal reads those bytes. `REACHED` in `fm_driver.py`
  makes the generator fail unless the original runs the partner release of the victim (0x375E) and the owner writes past
  the table (0x3784).
* Mode 2 notes (0x16E6) and the status read of the original's detection (see 0x2A8D): mode 2 is unreachable (0x37CC and
  0x389C write only 3 and 0), and the status reads are modelled as described in section 3.

## 10. Where each row went, and differences

Files: `src/sound/fm/fm_synth.c` (FmStart, FmDriverStart, FmDriverShutdown, FmProcessMessages, FmMessage, FmWrite,
FmTick, FmFill), `fm_chip.c` (the OPL writes, the timer model, the detection, the reset), `fm_timbre.c` (cache, heap,
eviction, the TIMB install), `fm_note.c` (notes, voices, register update), `fm_channel.c` (channel messages),
`fm_tables.c` (tables and computed tables), `fm_files.c` (the driver image and the timbre file), `fm_driver.h` (the
state and the internal API). `FmStart` is the game's install: the driver image is read (without it nothing runs), the
tables are loaded, then detect (0x304), start (0x305), open (0x501) and detect (0x304). Its writes are the original's:
the name SAMPLE.OPL at 0x02A0 (the oracle's install writes it too; the game's install is not traced), then the open, which writes nothing else.

Differences from the original, each one deliberate and documented in the code:
* `FmTick` only counts ticks. The driver has no per-tick routine: the Miles sequencer (game side) times the messages.
* The status register is a model: the synthesizer has no status register and no timers. Timer 1 shows as expired (0xC0)
  while the driver has it started, and the detection result follows the original's rule (section 3). A chip that does
  not answer (a reader returning 0xFF) gives 0, as the original does.
* `FmInstallTimbres` returns 0 where the original does not return, in three cases: a record that cannot be loaded (no
  free slot and no room, nothing to evict: the original's 0x2EA6 retries forever), a directory that ends without the
  pair (the original reads the same entry again and again), and a closed file whose last directory entry is not the
  pair (the original reads a stale entry forever). The port's loop does not run forever in these cases.
* The TIMB install of a block whose timbres do not fit the heap together: each load evicts a timbre of the same block,
  and the original cycles forever. The port does the same (it does not return), because the loop is the original's. The
  shipped files cannot reach it (1708 bytes of records against a 4096-byte heap).
* A TIMB block with a count of 0, or with fewer pair bytes than its count, is not a block here: 0x2D1C in the original
  reads on past the pairs (65536 words for a count of 0). `NextUnloadedTimbre` returns -1 (result 1). Undefined in the
  original.
* A record whose size word is 0xF000 or more: the original's 16-bit sum `heapUsed + size` wraps and the copy writes past
  the heap (memory of the driver is overwritten). The port refuses to load it (it evicts, then returns 0). Undefined in
  the original.
* `SAMPLE.OPL` larger than 64 KiB is not opened (the port's buffer). The shipped file is 2376 bytes.
* A name at 0x02A0 that is empty, or that the game folder does not have, is not opened: the handle is -1 and the result is 1. A 0x503 for a timbre that is not loaded then returns 0, as the original does (syn_open_name).
* A directory that is cut short at the end of the file, and a record that is cut short, are read as the original reads
  them: the bytes the file has are copied, and the rest of the buffer keeps what it had (0x54A is in the driver image).
* Messages before the first start (0x305) are not processed; the original would process them with uninitialised state.
  Messages after 0x306 are processed, as the original does.
* 0x306 writes its reset and OPL3-off only when the driver image is loaded: without the image the port has no tables to
  write from (the original always writes, since it has its image).
* The steal keys (0x19EC + 2 × note) are in the port's block at their place, so they overlap the owner bytes 18 to 20 as
  they do in the original. Outside the undefined path below, no path writes those owners: the owner writes are voices 0
  to 17, their second owners (voice + 3, up to 14) and the two self-release writes, so the outputs do not depend on what
  the steal keys held before a pass reads them.
* The entries of the dispatch table (0x00BA, 0x00C8) and the io block are not reproduced: the C functions are called
  directly.
* The level scale (0x3132) doubles a 16-bit product, so the high byte is taken from the low 16 bits. The port keeps the
  16-bit shift. The register values do not change: the difference is a level scale of 0 or 2, and at that scale no tl
  value changes (checked over every volume and expression pair that reaches it).
* The drum map (0x194A) has 128 keys. For a key of 0x80 or more on channel 9 the original reads and writes the bytes after
  the map (the notes, the owners and the steal keys). Such keys are not valid MIDI, and the port uses `key & 0x7F`.
  Undefined in the original and not reproduced.
* StealVoice's mode-3 branch takes the victim from word [bp-8] (0x3739). A pass that finds a four-operator voiced note sets
  it, and the later passes of the same call keep it when they find none: the port keeps `stealNote` over the passes too.
  Before any pass of the call has set it, [bp-8] is an uninitialised stack word of the original (its value depends on the
  caller's stack); the port then takes the voiced note of the smallest key. The shipped files never reach this branch
  (section 9). Undefined in the original and not reproduced.

## 11. Routines, branches and states the manifest did not list

| Row | Where |
|---|---|
| 0x2ADC IRET trampoline of 0x2A95 | `fm_chip.c` (no port equivalent: it restores the interrupt flag) |
| 0x1394, 0x1396, 0x1398 (init state): written to zero by 0x2F72, read nowhere | not translated (no behaviour depends on them) |
| 0x1736, 0x174A (set 1 register 0x20 bytes): used by the secondary pass (0x3238..0x3242) | `g_fm`'s `reg20[1][0]` and `reg20[1][1]`, from the record bytes 0x0E and 0x14 |
| 0x3E9B loop over the TIMB block | `FmInstallTimbres` |
| 0x3DFB result: 1 on every path (no name, failed open, success) | `FmOpenTimbreFile` returns 1 |
| restart (0x305 again) keeps the channel controllers and the note fields | `FmDriverStart` (section 2) |
| messages after shutdown are processed | `FmDriverShutdown`, `FmProcessMessages` |
| 0x3E1F: statuses F1..FF read two data bytes and do nothing; sysex is skipped with its length; the count is the number of messages | `FmProcessMessages` |
| 0x3F91 result 0 | `FmSetTimbreLock` returns 0 |
| 0x3D82 result from the status reads | `FmDetectChip` (section 3) |
| 0x3B60 controller 0x71 with no timbre on the channel: no change | `ControlChange` |
| 0x39C0 NoteOn with no timbre for the slot: returns before the stamp is bumped | `FmNoteOn` |
| 0x39C0 NoteOn with no free note: the stamp is bumped, then returns | `FmNoteOn` |
| 0x39C0 NoteOn with a record size other than 0x19 or 0x0E: the note stays active with its old voice, and no voice is allocated | `FmNoteOn` |
| 0x3AAF and 0x7B match the note's pitch key; NoteOff matches its key: drum notes (pitch key from record byte 2) are not released by the sustain release or all-notes-off | `FmReleaseSustained`, `ControlChange` |
| header words of DriverInit: 0x00C, 0x010, 0x012, 0x014, 0x02E and 0x212 (0x212 and 0x014 are zeroed after setSegments stored CS there), and the info block at 0x210..0x21E. No routine of the driver reads them (the words at 0x0016..0x001A are the caller's port, section 10) | not translated: the port has no header |
| 0x138E (the heap segment, written by 0x2F72) and 0x13C6 (the note's record segment, written by NoteOn at 0x3A70) | not translated: the port keeps the offsets (section 8) |
| the per-note word arrays of section 8 (0x15CE..0x184E) | the byte fields of `FmNote`: `reg20`, `tl`, `feedback`, `regE0` (the same values) |

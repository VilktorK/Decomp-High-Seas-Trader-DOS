# The sound drivers in the portable build: miles_driver.c

In DOS the Miles library calls 16-bit drivers through INT 66h. The game installs `SBPRO.DIG` (digital sound) and
`SBPRO2.MDI` (FM music) for a Sound Blaster Pro. `MssCallDriver` in `miles_driver.c` answers each function of these two
drivers with what the driver's own code returns, and keeps the driver's state at the same offsets of its image. The drivers
of other cards are not emulated, so the game never installs them: when `SOUND.CFG` names any other card, `HW_SOUND_CARD` in
`LoadSoundConfig` gives the game the setting of the Sound Blaster Pro 2. A `SOUND.CFG` without sound stays without sound.

`tools/replay.py --sound` compares this with the real driver code, which runs in the emulator (`docs/replays.md`).

## The parts

| Part | What it does |
|---|---|
| `MssCallDriver` | The functions 0x300 to 0x306, 0x401 to 0x404 (digital) and 0x501 to 0x505 (music). It holds the timer lock around a call, as the original does. |
| `MssMixSample` | The set-up of the mixer, then `SoundMix` for each buffer of a sample. |
| `HstSoundNext`, `HstSoundRun` | The time of the sound hardware in microseconds: the ticks of the timer, and the end of each block that the card plays. |
| `HstMilesFill` | The audio device's callback. For each frame it runs the time of that frame, then adds the byte of the DAC and the frame of the FM chip. |

The card is a Sound Blaster Pro 2 at port 220h with IRQ 7 and DMA channel 1.

## The card

- **Rate.** `SBPRO.DIG` programs the time constant `256 - 1000000 / rate`, with the doubled rate for stereo. A byte then takes
  `256 - constant` microseconds, so 11111 Hz gives 90.
- **Blocks.** The card plays two blocks in turn. At the end of each one the driver's interrupt handler (0x672) turns the
  position word, which `MssDigTimerCallback` reads to fill the other block.
- **Stop.** Function 0x402 only asks for a stop. The card stops at the end of its block, and a later start goes on with the
  next one.
- **Detection.** Function 0x304 returns the DSP version (3.02) at the card's settings, and 0 at others after the driver's
  wait of 35 retraces.
- **Shutdown.** Function 0x306 waits 22 retraces with interrupts off.

## The image and its byte order

The file has its numbers little-endian. The library reads the image through its own records, so the init (0x300) turns the
numbers that it reads into the processor's order: the mode table, and the io blocks. From then on all numbers of the image
have that order. The queue of messages and the timbre block are bytes, and `src/sound/fm` reads them as such.

## What is simpler than the hardware

- The digital sound and the music are added at equal level, each at half its range so that the sum never clips. The volumes of the
  Audio menu (`mods/audio`) scale them, and then the sum is limited to 16 bits. The mixer chip of the card, its filters and its
  analogue output are not modelled.
- The DAC's byte is held until the next one, at the 44100 frames a second of the audio device.
- In stereo the first byte goes to the left. No replay checks this, because the game plays mono.
- `MssMixSample` does not write the mixer's globals (`g_mixFlags` and the others of that group). Nothing else reads them.

## Not read in the drivers

The library calls neither the digital functions 0x303 and 0x400 nor the music functions 0x500 and 0x506 in this game. They
return -1 here.

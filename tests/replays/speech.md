# Replay: the spoken lines

`tests/replays/speech.txt` plays the two spoken lines of leaving the port: "You do not have a helmsman" (`pv38.raw`) and "Now
that you can afford them" (`pv01.raw`). The game streams them from the folder `rawdigi`, which the copy behind this project
lacks. `CROWDMX.VOC` and `HRTYCHR.VOC` stand in for them.

- The first question is spoken to its end. The second time it is cut off by the click on NO.
- Reached with `--sound`: `StartSoundStream` 0x10C99, `LoadSoundStreamBuffer` 0x10B8B, `UpdateSoundStream` 0x10BED and
  `CloseSoundStream` 0x10C47.
- The first letter of a line's name is the captain's nation: t Dutch, p English, s Spanish and Portuguese, q French.

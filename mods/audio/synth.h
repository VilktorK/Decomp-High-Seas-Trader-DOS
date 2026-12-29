/* Plays the MIDI messages of the game's music with a SoundFont (TinySoundFont, in third_party/tinysoundfont).
 *
 * SynthUse, SynthMessage and SynthFill must not run at the same time: the audio thread calls the last two, so the window calls
 * SynthUse between PlatformLockAudio and PlatformUnlockAudio.
 */
#ifndef MODS_AUDIO_SYNTH_H
#define MODS_AUDIO_SYNTH_H

#ifdef __cplusplus
extern "C" {
#endif

#define SYNTH_RATE 44100

typedef struct tsf SoundFont;

/* Reads a SoundFont 2 file from memory. NULL: it is none. */
SoundFont *SynthRead(const void *data, int size);
void SynthFree(SoundFont *font);
/* Plays with this SoundFont from the next note on. NULL: with none. It takes over the instruments and the volumes that the music
 * has set so far, so it can change in the middle of a piece. */
void SynthUse(SoundFont *font);
/* One message of a MIDI channel: a status byte and two data bytes. */
void SynthMessage(int status, int data1, int data2);
/* Writes count stereo frames at SYNTH_RATE. Without a SoundFont it leaves them as they are. */
void SynthFill(short *frames, int count);

#ifdef __cplusplus
}
#endif

#endif

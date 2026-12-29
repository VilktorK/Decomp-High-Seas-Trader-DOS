/* Hands the music to the SoundFont player. FmChannelMessage and FmFill here stand in the place of the originals (MOD_HOOKS in
 * mod.cmake) and always call them first: the FM chip gets the same writes at the same times, whoever is heard.
 */
#include "sound/sound.h"
#include "sound/fm/fm_driver.h"

#include "synth.h"

void HstOriginal_FmChannelMessage(int status, int data1, int data2);
void HstOriginal_FmFill(short *frames, int count);

void FmChannelMessage(int status, int data1, int data2)
{
    HstOriginal_FmChannelMessage(status, data1, data2);
#ifndef HST_HEADLESS
    SynthMessage(status, data1, data2);
#endif
}

void FmFill(short *frames, int count)
{
    HstOriginal_FmFill(frames, count);
#ifndef HST_HEADLESS
    SynthFill(frames, count);
#endif
}

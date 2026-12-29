#include "synth.h"

#include <string.h>

#define TSF_IMPLEMENTATION
#define TSF_NO_STDIO
#include "tsf.h"

#define CHANNELS 16
#define DRUMS 9
#define BLOCK 64            /* frames that are made at once, 1.5 ms: one at a time would cost far more */
#define GAIN_DB (-16.0f)    /* the 20 pieces are then as loud as with the FM chip, on average, with a common SoundFont */

/* What the music has set on a channel. */
typedef struct Channel {
    int program;
    int bend;               /* 0 to 16383 */
    int control[128];
} Channel;

static Channel g_channels[CHANNELS];
static SoundFont *g_font;
static short g_block[2 * BLOCK];
static int g_blockAt = BLOCK;       /* the next frame of g_block */

/* Whether the file has the version 2. SF3 files have the same form, but TinySoundFont would play their samples as noise. */
static int IsSoundFont2(const unsigned char *data, int size)
{
    int at = 24;            /* the entries of the list INFO: a name, the length, and the content */

    if (size < at || memcmp(data, "RIFF", 4) != 0 || memcmp(data + 8, "sfbkLIST", 8) != 0 || memcmp(data + 20, "INFO", 4) != 0) {
        return 0;
    }
    while (at + 12 <= size) {
        unsigned int length = data[at + 4] | data[at + 5] << 8 | data[at + 6] << 16 | (unsigned int)data[at + 7] << 24;

        if (memcmp(data + at, "ifil", 4) == 0) {
            return data[at + 8] == 2;
        }
        if (length > (unsigned int)(size - at - 8)) {
            return 0;
        }
        at += 8 + (int)length;
    }
    return 0;
}

SoundFont *SynthRead(const void *data, int size)
{
    SoundFont *font = IsSoundFont2(data, size) ? tsf_load_memory(data, size) : NULL;

    if (font != NULL) {
        tsf_set_output(font, TSF_STEREO_INTERLEAVED, SYNTH_RATE, GAIN_DB);
    }
    return font;
}

void SynthFree(SoundFont *font)
{
    tsf_close(font);
}

static void Send(int status, int data1, int data2)
{
    int channel = status & 0x0F;

    switch (status & 0xF0) {
    case 0x80:
        tsf_channel_note_off(g_font, channel, data1);
        break;
    case 0x90:
        tsf_channel_note_on(g_font, channel, data1, data2 / 127.0f);
        break;
    case 0xB0:
        tsf_channel_midi_control(g_font, channel, data1, data2);
        break;
    case 0xC0:
        tsf_channel_set_presetnumber(g_font, channel, data1, channel == DRUMS);
        break;
    case 0xE0:
        tsf_channel_set_pitchwheel(g_font, channel, data2 << 7 | data1);
        break;
    default:
        break;
    }
}

void SynthUse(SoundFont *font)
{
    /* The range of the pitch bend is controller 6 after 100 and 101 have chosen it. */
    static const int controls[] = { 101, 100, 6, 38, 7, 10, 11, 64 };
    int channel;
    size_t i;

    g_font = font;
    g_blockAt = BLOCK;
    if (font == NULL) {
        return;
    }
    tsf_reset(font);
    for (channel = 0; channel < CHANNELS; channel++) {
        const Channel *set = &g_channels[channel];

        for (i = 0; i < sizeof controls / sizeof controls[0]; i++) {
            Send(0xB0 | channel, controls[i], set->control[controls[i]]);
        }
        Send(0xC0 | channel, set->program, 0);
        Send(0xE0 | channel, set->bend & 0x7F, set->bend >> 7);
    }
}

void SynthMessage(int status, int data1, int data2)
{
    Channel *channel = &g_channels[status & 0x0F];

    switch (status & 0xF0) {
    case 0xB0:
        if (data1 >= 110 && data1 <= 120) {
            return; /* the Miles library has a use of its own for these */
        }
        channel->control[data1 & 0x7F] = data2;
        break;
    case 0xC0:
        channel->program = data1;
        break;
    case 0xE0:
        channel->bend = data2 << 7 | data1;
        break;
    default:
        break;
    }
    if (g_font != NULL) {
        Send(status, data1, data2);
    }
}

void SynthFill(short *frames, int count)
{
    if (g_font == NULL) {
        return;
    }
    for (; count > 0; count--) {
        if (g_blockAt == BLOCK) {
            tsf_render_short(g_font, g_block, BLOCK, 0);
            g_blockAt = 0;
        }
        *frames++ = g_block[2 * g_blockAt];
        *frames++ = g_block[2 * g_blockAt + 1];
        g_blockAt++;
    }
}

/* SOURCES: mods/audio/synth.c */
/* LIBS: sdl2 */
/* FLAGS: -Ithird_party/tinysoundfont */
/* The SoundFont player with the files of synth.py, whose instruments are sine waves: the pitch and the loudness of what it plays. */
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "SDL.h"

#include "../../mods/audio/synth.h"

#define FRAMES 8820             /* 0.2 seconds */
#define NOTE_ON(channel) (0x90 | (channel))
#define NOTE_OFF(channel) (0x80 | (channel))
#define CONTROL(channel) (0xB0 | (channel))
#define PROGRAM(channel) (0xC0 | (channel))
#define BEND(channel) (0xE0 | (channel))

static const char *g_folder;
static short g_frames[2 * FRAMES];
static int g_failures;

#define CHECK(condition)                                                        \
    do {                                                                        \
        if (!(condition)) {                                                     \
            fprintf(stderr, "%s:%d: failed: %s\n", __FILE__, __LINE__, #condition); \
            g_failures++;                                                       \
        }                                                                       \
    } while (0)

static SoundFont *Read(const char *name)
{
    char path[1024];
    size_t size;
    void *data;
    SoundFont *font;

    snprintf(path, sizeof path, "%s/%s", g_folder, name);
    data = SDL_LoadFile(path, &size);
    CHECK(data != NULL);
    font = SynthRead(data, (int)size);
    SDL_free(data);
    return font;
}

/* What the Miles library sends for each channel before the first piece. */
static void Begin(void)
{
    static const int values[][2] = { { 1, 0 }, { 7, 127 }, { 10, 64 }, { 11, 127 }, { 64, 0 }, { 100, 0 }, { 101, 0 }, { 38, 0 }, { 6, 2 } };
    int channel;
    size_t i;

    for (channel = 0; channel < 16; channel++) {
        SynthMessage(PROGRAM(channel), 0, 0);
        SynthMessage(BEND(channel), 0, 64);
        for (i = 0; i < sizeof values / sizeof values[0]; i++)
            SynthMessage(CONTROL(channel), values[i][0], values[i][1]);
    }
}

/* Plays on, and gives the loudness of this pitch: the amplitude of the sine wave in the sum of both sides. */
static double Hear(double pitch)
{
    double real = 0.0, imaginary = 0.0;
    int i;

    SynthFill(g_frames, FRAMES);
    for (i = 0; i < FRAMES; i++) {
        double angle = 2.0 * 3.14159265358979 * pitch * i / SYNTH_RATE, sum = g_frames[2 * i] + g_frames[2 * i + 1];

        real += sum * cos(angle);
        imaginary += sum * sin(angle);
    }
    return 2.0 * sqrt(real * real + imaginary * imaginary) / FRAMES;
}

/* The next 0.2 seconds hold this pitch, and nothing at the others. */
static int Only(double pitch)
{
    static const double others[] = { 441.0, 882.0, 1764.0, 3150.0 };
    double loud = Hear(pitch);
    int only = loud > 1000.0;
    size_t i;

    for (i = 0; i < sizeof others / sizeof others[0]; i++) {
        double real = 0.0;
        int n;

        if (fabs(others[i] - pitch) < 100.0)
            continue;
        for (n = 0; n < FRAMES; n++)
            real += g_frames[2 * n] * cos(2.0 * 3.14159265358979 * others[i] * n / SYNTH_RATE);
        only = only && fabs(2.0 * real / FRAMES) < loud / 20.0;
    }
    return only;
}

static int Silent(void)
{
    int i;

    SynthFill(g_frames, FRAMES);
    for (i = 0; i < 2 * FRAMES; i++)
        if (g_frames[i] != 0)
            return 0;
    return 1;
}

int main(int argc, char **argv)
{
    SoundFont *tones, *signal;
    short whole[2 * 1000], parts[2 * 1000];
    double full;
    int i;

    (void)argc;
    g_folder = argv[1];

    /* What is no SoundFont 2: nothing, noise, a short file, and version 3. */
    CHECK(SynthRead("", 0) == NULL && SynthRead("RIFF of something else, longer than a header", 44) == NULL);
    CHECK(Read("synth.c") == NULL && Read("version3.sf2") == NULL);
    tones = Read("tones.sf2");
    signal = Read("signal.sf2");
    CHECK(tones != NULL && signal != NULL);
    if (g_failures)
        return 1;

    /* Without a SoundFont the frames stay as they are. */
    Begin();
    g_frames[0] = 7;
    SynthMessage(NOTE_ON(1), 69, 127);
    SynthFill(g_frames, 1);
    CHECK(g_frames[0] == 7);

    /* The keys, the program, the end of a note, and the drums. Program 9 is not there: the instrument stays. */
    SynthUse(tones);
    CHECK(Silent());
    SynthMessage(NOTE_ON(1), 69, 127);
    CHECK(Only(441.0) && Only(441.0));
    SynthMessage(NOTE_ON(1), 69, 0);
    Hear(441.0);
    CHECK(Silent());
    SynthMessage(NOTE_ON(1), 81, 127);
    CHECK(Only(882.0));
    SynthMessage(NOTE_OFF(1), 81, 0);
    Hear(441.0);
    SynthMessage(PROGRAM(1), 5, 0);
    SynthMessage(PROGRAM(1), 9, 0);
    SynthMessage(NOTE_ON(1), 81, 127);
    CHECK(Only(1764.0));
    SynthMessage(NOTE_OFF(1), 81, 0);
    Hear(441.0);
    SynthMessage(PROGRAM(9), 25, 0);
    SynthMessage(NOTE_ON(9), 40, 127);
    CHECK(Only(3150.0));
    SynthMessage(NOTE_OFF(9), 40, 0);
    Hear(441.0);

    /* The volume, the side, the bend by its range, and the controllers of the Miles library. */
    SynthMessage(PROGRAM(1), 0, 0);
    SynthMessage(NOTE_ON(1), 69, 127);
    full = Hear(441.0);
    SynthMessage(CONTROL(1), 120, 0);
    SynthMessage(CONTROL(1), 116, 0);
    CHECK(fabs(Hear(441.0) - full) < full / 20.0);
    SynthMessage(CONTROL(1), 7, 64);
    CHECK(Hear(441.0) < full / 2.0);
    SynthMessage(CONTROL(1), 7, 127);
    SynthMessage(CONTROL(1), 10, 0);
    Hear(441.0);            /* it starts in the old block */
    Hear(441.0);
    for (i = 0; i < FRAMES && g_frames[2 * i + 1] == 0; i++)
        ;
    CHECK(i == FRAMES);
    SynthMessage(CONTROL(1), 10, 64);
    SynthMessage(BEND(1), 0x7F, 0x7F);
    CHECK(Hear(441.0 * pow(2.0, 2.0 / 12.0)) > full / 2.0);
    SynthMessage(CONTROL(1), 6, 12);
    CHECK(Only(882.0));

    /* A change in the middle of the piece: the notes end, and the next ones have the program, the bend and the volume that the
     * music set before, also while no SoundFont played. */
    SynthUse(NULL);
    SynthMessage(PROGRAM(1), 5, 0);
    SynthMessage(CONTROL(1), 7, 100);
    SynthUse(tones);
    Hear(441.0);
    CHECK(Silent());
    SynthMessage(NOTE_ON(1), 69, 127);
    CHECK(Only(1764.0) && Hear(1764.0) < full * 0.8);
    SynthMessage(BEND(1), 0, 64);
    SynthUse(signal);
    CHECK(Silent());
    SynthMessage(NOTE_ON(1), 50, 127);
    CHECK(Only(3150.0));

    /* Frames come out the same in one piece and one by one. */
    Begin();
    SynthUse(tones);
    SynthFree(signal);
    signal = Read("tones.sf2");
    Hear(441.0);
    SynthUse(tones);
    SynthMessage(NOTE_ON(2), 60, 100);
    SynthFill(whole, 1000);
    SynthUse(signal);
    SynthMessage(NOTE_ON(2), 60, 100);
    for (i = 0; i < 1000; i++)
        SynthFill(parts + 2 * i, 1);
    CHECK(memcmp(whole, parts, sizeof whole) == 0 && whole[2 * 500] != 0);
    SynthUse(NULL);
    SynthFree(signal);
    SynthFree(tones);
    return g_failures != 0;
}

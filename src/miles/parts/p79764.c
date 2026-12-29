/* Part p79764 of the Miles library (AIL 3.01), unit m79764: the lock of the synth memory, the controller state of the
 * wave synthesizer (MssStoreChannelState), the patch lookup, the pitch and volume of its voices, the event handler, and
 * the create and destroy calls of the synthesizer. Its record layouts are the ones of miles.h.
 */
#include <string.h>

#include "miles/miles.h"

/* The rows of channelTable are the controller tables of MssStoreChannelState: row k is at 0x14 + 0x40 * k. */
enum {
    ROW_PROGRAM,        /* 0x14  program change */
    ROW_BEND_LOW,       /* 0x54  pitch bend, low byte */
    ROW_BEND_HIGH,      /* 0x94  pitch bend, high byte */
    ROW_CTRL110,        /* 0xD4 */
    ROW_CTRL111,        /* 0x114 */
    ROW_CTRL112,        /* 0x154 */
    ROW_CTRL114,        /* 0x194 the bank of a program change */
    ROW_CTRL115,        /* 0x1D4 */
    ROW_CTRL119,        /* 0x214 */
    ROW_CTRL1,          /* 0x254 modulation */
    ROW_CTRL7,          /* 0x294 volume */
    ROW_CTRL10,         /* 0x2D4 pan */
    ROW_CTRL11,         /* 0x314 expression */
    ROW_CTRL64,         /* 0x354 sustain */
    ROW_CTRL91,         /* 0x394 */
    ROW_CTRL93,         /* 0x3D4 */
    ROW_CTRL6,          /* 0x414 pitch bend range (data entry) */
    ROW_COUNT
};

/* A frequency for each MIDI note, an octave above the usual pitch (880 for note 69). Only ratios of them are used. */
/* GLOBAL: HST 0x00079564 */
static const int g_noteTableUnk[128] = {
        8,    17,    18,    19,    20,    21,    23,    24,    26,    27,    29,    30,
       32,    34,    36,    38,    41,    43,    46,    49,    51,    55,    58,    61,
       65,    69,    73,    77,    82,    87,    92,    98,   103,   110,   116,   123,
      130,   138,   146,   155,   164,   174,   185,   196,   207,   220,   233,   247,
      261,   277,   293,   311,   329,   349,   370,   392,   415,   440,   466,   493,
      523,   554,   587,   622,   659,   698,   740,   784,   830,   880,   932,   987,
     1046,  1108,  1174,  1244,  1318,  1396,  1480,  1568,  1661,  1760,  1864,  1975,
     2093,  2217,  2349,  2488,  2636,  2793,  2960,  3136,  3322,  3520,  3729,  3951,
     4186,  4435,  4699,  4977,  5273,  5587,  5920,  6272,  6644,  7040,  7459,  7902,
     8372,  8870,  9398,  9955, 10547, 11174, 11840, 12544, 13289, 14080, 14918, 15804,
    16745, 17740, 18796, 19910, 21094, 22348, 23680, 25088
};

/* FUNCTION: HST 0x00079764 */
void MssLockSynthMemory(void)
{
    if (g_synthMemoryLocked == 0) {
        MssLockLinearRange(MssLockSynthMemory, MssUnlockSynthMemory);
        g_synthMemoryLocked = 1;
    }
}

/* FUNCTION: HST 0x00079790 */
void __cdecl MssStoreChannelState(int *channelTable, int status, int data1, int data2)
{
    int channel, kind;

    kind = status & 0xf0;
    channel = status & 0xf;
    switch (kind) {
    case 0xc0:
        channelTable[ROW_PROGRAM * 16 + channel] = (unsigned char)data1;
        break;
    case 0xe0:
        channelTable[ROW_BEND_LOW * 16 + channel] = (unsigned char)data1;
        channelTable[ROW_BEND_HIGH * 16 + channel] = (unsigned char)data2;
        break;
    case 0xb0:
        switch (data1) {
        case 0x6e:
            channelTable[ROW_CTRL110 * 16 + channel] = (unsigned char)data2;
            break;
        case 0x6f:
            channelTable[ROW_CTRL111 * 16 + channel] = (unsigned char)data2;
            break;
        case 0x70:
            channelTable[ROW_CTRL112 * 16 + channel] = (unsigned char)data2;
            break;
        case 0x72:
            channelTable[ROW_CTRL114 * 16 + channel] = (unsigned char)data2;
            break;
        case 0x73:
            channelTable[ROW_CTRL115 * 16 + channel] = (unsigned char)data2;
            break;
        case 0x77:
            channelTable[ROW_CTRL119 * 16 + channel] = (unsigned char)data2;
            break;
        case 0x01:
            channelTable[ROW_CTRL1 * 16 + channel] = (unsigned char)data2;
            break;
        case 0x07:
            channelTable[ROW_CTRL7 * 16 + channel] = (unsigned char)data2;
            break;
        case 0x0a:
            channelTable[ROW_CTRL10 * 16 + channel] = (unsigned char)data2;
            break;
        case 0x0b:
            channelTable[ROW_CTRL11 * 16 + channel] = (unsigned char)data2;
            break;
        case 0x40:
            channelTable[ROW_CTRL64 * 16 + channel] = (unsigned char)data2;
            break;
        case 0x5b:
            channelTable[ROW_CTRL91 * 16 + channel] = (unsigned char)data2;
            break;
        case 0x5d:
            channelTable[ROW_CTRL93 * 16 + channel] = (unsigned char)data2;
            break;
        case 0x06:
            channelTable[ROW_CTRL6 * 16 + channel] = (unsigned char)data2;
            break;
        }
        break;
    }
}

/* FUNCTION: HST 0x00079945 */
/* Register arguments: EAX patchTable, EDX bank, EBX patch. */
PatchEntry *MssFindPatchEntry(void *patchTable, int bank, int patch)
{
    PatchEntry *entry;
    int i;

    for (entry = patchTable, i = 0; i < 0x200; i++, entry++) {
        if (entry->bank == -1)
            return NULL;
        if (entry->bank == bank && entry->patch == patch)
            return entry;
    }
    return NULL;
}

/* FUNCTION: HST 0x0007996E */
/* Register arguments: EAX synth, EDX voice. */
void MssUpdateVoiceVolumeAndPan(WaveSynth *synth, int voice)
{
    int channelVolume, volume, channel;

    channel = synth->voiceChannel[voice];
    channelVolume = synth->channelTable[ROW_CTRL7][channel];
    volume = synth->voiceVelocity[voice] * (channelVolume * synth->channelTable[ROW_CTRL11][channel] / 127) / 127;
    AIL_set_sample_volume(synth->voiceSample[voice], volume);
    AIL_set_sample_pan(synth->voiceSample[voice], synth->channelTable[ROW_CTRL10][channel]);
}

/* FUNCTION: HST 0x000799DA */
/* Register arguments: EAX synth, EDX voice. The 14-bit pitch bend becomes a distance from the centre and its sign.
 * bentNote is the voice's note moved by the channel's whole bend range; the playback rate goes that far of the way
 * from the note's frequency to that note's. Channel 9 does not apply the patch's root key. */
void MssUpdateVoicePitch(WaveSynth *synth, int voice)
{
    /* The registers and stack slots of the original depend on this order. */
    int bend, bentFreq, sign, note, rootKey;
    int bentNote, rate, rootFreq, noteFreq, channel;

    channel = synth->voiceChannel[voice];
    rootKey = synth->voiceRootKey[voice];
    rate = synth->voiceRate[voice];
    note = synth->voiceNote[voice];
    bend = synth->channelTable[ROW_BEND_LOW][channel] | (synth->channelTable[ROW_BEND_HIGH][channel] << 7);
    if (bend > 0x2000) {
        sign = 1;
        bend -= 0x1fff;
    } else if (bend < 0x2000) {
        bend = 0x2000 - bend;
        sign = -1;
    } else {
        bend = 0;
        sign = 0;
    }
    bentNote = sign * synth->channelTable[ROW_CTRL6][channel] + note;
    if (bentNote < 0)
        bentNote = 0;
    if (bentNote > 0x7f)
        bentNote = 0x7f;
    rootFreq = g_noteTableUnk[rootKey];
    noteFreq = g_noteTableUnk[note];
    bentFreq = noteFreq + (g_noteTableUnk[bentNote] - noteFreq) * bend / 0x2000;
    if (channel != 9)
        rate = rate * noteFreq / rootFreq * bentFreq / noteFreq;
    else
        rate = rate * bentFreq / noteFreq;
    AIL_set_sample_playback_rate(synth->voiceSample[voice], rate);
}

/* FUNCTION: HST 0x00079AE4 */
int __cdecl MssHasTimbre(MdiDriver *driver, int bank, int patch)
{
    return MssFindPatchEntry(driver->synth->patchTable, bank, patch) != NULL;
}

/* FUNCTION: HST 0x00079B09 */
int __cdecl MssHandleSynthEvent(MdiDriver *driver, Sequence *sequence, int status, int data1, int data2)
{
    WaveSynth *synth;
    int channel, type, voice;
    unsigned int best;
    int i;

    synth = driver->synth;
    type = status & 0xf0;
    channel = status & 0xf;
    if (type == 0xb0 || type == 0xc0 || type == 0xe0)
        MssStoreChannelState(&synth->channelTable[0][0], status, data1, data2);
    if (type == 0x90 && data2 == 0)
        type = 0x80;
    switch (type) {
    case 0xb0:
        switch (data1) {
        case 7:
        case 10:
        case 11:
            for (voice = 0; voice < synth->voiceCount; voice++) {
                if (synth->voiceChannel[voice] == channel && AIL_sample_status(synth->voiceSample[voice]) == AIL_SAMPLE_PLAYING)
                    MssUpdateVoiceVolumeAndPan(synth, voice);
            }
            break;
        case 6:
            for (voice = 0; voice < synth->voiceCount; voice++) {
                if (synth->voiceChannel[voice] == channel && AIL_sample_status(synth->voiceSample[voice]) == AIL_SAMPLE_PLAYING)
                    MssUpdateVoicePitch(synth, voice);
            }
            break;
        case 123:
            for (voice = 0; voice < synth->voiceCount; voice++) {
                if (synth->voiceChannel[voice] == channel && AIL_sample_status(synth->voiceSample[voice]) == AIL_SAMPLE_PLAYING)
                    AIL_end_sample(synth->voiceSample[voice]);
            }
            break;
        }
        return 0;
    case 0xc0:
        synth->channelPatch[channel] = MssFindPatchEntry(synth->patchTable,
                                                         synth->channelTable[ROW_CTRL114][channel], data1);
        return 0;
    case 0xe0:
        for (voice = 0; voice < synth->voiceCount; voice++) {
            if (synth->voiceChannel[voice] == channel && AIL_sample_status(synth->voiceSample[voice]) == AIL_SAMPLE_PLAYING)
                MssUpdateVoicePitch(synth, voice);
        }
        return 0;
    case 0x90:
        if (channel == 9)
            synth->channelPatch[channel] = MssFindPatchEntry(synth->patchTable, 0x7f, data1);
        if (synth->channelPatch[channel] == NULL)
            return 0;
        for (voice = 0; voice < synth->voiceCount; voice++) {
            if (AIL_sample_status(synth->voiceSample[voice]) == AIL_SAMPLE_DONE)
                break;
        }
        if (voice == synth->voiceCount) {
            best = 0xffffffff;
            for (i = 0; i < synth->voiceCount; i++) {
                if (synth->voiceSerial[i] <= best) {
                    best = synth->voiceSerial[i];
                    voice = i;
                }
            }
            AIL_end_sample(synth->voiceSample[voice]);
        }
        synth->voiceChannel[voice] = channel;
        synth->voiceNote[voice] = data1;
        synth->voiceRootKey[voice] = synth->channelPatch[channel]->rootKey;
        synth->voiceRate[voice] = synth->channelPatch[channel]->sampleRate;
        synth->voiceVelocity[voice] = data2;
        synth->voiceSerial[voice] = synth->serialCounter++;
        AIL_init_sample(synth->voiceSample[voice]);
        AIL_set_sample_type(synth->voiceSample[voice], synth->channelPatch[channel]->format,
                            synth->channelPatch[channel]->flags);
        AIL_set_sample_address(synth->voiceSample[voice],
                               (char *)synth->patchTable + synth->channelPatch[channel]->offset,
                               synth->channelPatch[channel]->length);
        MssUpdateVoicePitch(synth, voice);
        MssUpdateVoiceVolumeAndPan(synth, voice);
        AIL_start_sample(synth->voiceSample[voice]);
        return 1;
    case 0x80:
        if (channel == 9)
            return 0;
        for (voice = 0; voice < synth->voiceCount; voice++) {
            if (synth->voiceChannel[voice] == channel && synth->voiceNote[voice] == data1
                && AIL_sample_status(synth->voiceSample[voice]) == AIL_SAMPLE_PLAYING) {
                AIL_end_sample(synth->voiceSample[voice]);
                return 1;
            }
        }
        return 0;
    }
    return 0;
}

/* FUNCTION: HST 0x00079EFD */
WaveSynth *__cdecl MssCreateWaveSynth(DigDriver *dig, MdiDriver *mdiDriver, void *patchTable, int polyphony)
{
    WaveSynth *synth;
    int i;

    MssLockSynthMemory();
    synth = MssAllocLockedMemory(sizeof(WaveSynth));
    if (synth == NULL) {
        strcpy(g_errorMessage, "Insufficient memory for HWAVE descriptor\n");
        return NULL;
    }
    synth->digDriver = dig;
    synth->mdiDriver = mdiDriver;
    synth->patchTable = patchTable;
    synth->eventCallbackSaved = AIL_register_event_callback(mdiDriver, MssHandleSynthEvent);
    synth->timbreCallbackSaved = AIL_register_timbre_callback(mdiDriver, MssHasTimbre);
    mdiDriver->synth = synth;
    i = 0;
    for (; i < 16; i++) {
        synth->channelTable[ROW_PROGRAM][i] = 0;
        synth->channelTable[ROW_BEND_LOW][i] = 0;
        synth->channelTable[ROW_BEND_HIGH][i] = 0x40;
        synth->channelTable[ROW_CTRL114][i] = 0;
        synth->channelTable[ROW_CTRL7][i] = 0x7f;
        synth->channelTable[ROW_CTRL10][i] = 0x40;
        synth->channelTable[ROW_CTRL11][i] = 0x7f;
        synth->channelTable[ROW_CTRL6][i] = g_pitchBendRange;
    }
    synth->voiceCount = 0;
    for (; (polyphony > 16 ? 16 : polyphony) > synth->voiceCount; synth->voiceCount++) {
        synth->voiceSample[synth->voiceCount] = AIL_allocate_sample_handle(synth->digDriver);
        if (synth->voiceSample[synth->voiceCount] == NULL)
            break;
    }
    i = 0;
    for (; i < 16; i++)
        synth->channelPatch[i] = NULL;
    for (i = 0; i < synth->voiceCount; i++)
        synth->voiceChannel[i] = -1;
    synth->serialCounter = 0;
    return synth;
}

/* FUNCTION: HST 0x0007A075 */
/* The original ends with a jump to the epilogue of MssHandleSynthEvent (0x79EF6), which pops the two bytes of the
 * arguments of MssFreeLockedMemory. */
void __cdecl MssDestroyWaveSynth(WaveSynth *synth)
{
    int i;

    for (i = 0; i < synth->voiceCount; i++)
        AIL_release_sample_handle(synth->voiceSample[i]);
    AIL_register_event_callback(synth->mdiDriver, synth->eventCallbackSaved);
    AIL_register_timbre_callback(synth->mdiDriver, synth->timbreCallbackSaved);
    MssFreeLockedMemory(synth, sizeof(WaveSynth));
}

/* FUNCTION: HST 0x0007A0C9 */
void MssUnlockSynthMemory(void)
{
    if (g_synthMemoryLocked != 0) {
        MssUnlockLinearRange(MssLockSynthMemory, MssUnlockSynthMemory);
        g_synthMemoryLocked = 0;
    }
}

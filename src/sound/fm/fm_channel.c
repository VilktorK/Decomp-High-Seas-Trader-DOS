/* The channel messages of the driver (0x3AE5): the status's high nibble picks the handler, the channel is its low
 * nibble. Controllers store their value for the channel; the ones that change the sound also send their dirty bits to
 * each sounding note of the channel, which then writes its registers.
 */
#include "fm_driver.h"
#include "sound/sound.h"

#define STATUS_NOTE_OFF 0x80
#define STATUS_NOTE_ON 0x90
#define STATUS_CONTROL 0xB0
#define STATUS_PROGRAM 0xC0
#define STATUS_PITCH 0xE0

/* The loop of 0x3BE4: each sounding note of the channel gets the dirty bits and is updated. */
static void MarkChannelNotes(int channel, int bits)
{
    int i;
    for (i = 0; i < FM_NOTES; i++) {
        FmNote *note = &g_fm.note[i];
        if (note->active == 0 || note->channel != channel)
            continue;
        note->dirty |= (unsigned char)bits;
        FmUpdateNote(i);
    }
}

/* 0x3C51: controller 0x79, reset all controllers of the channel. */
static void ResetControllers(int channel)
{
    FmChannel *c = &g_fm.channel[channel];
    c->sustain = 0;
    FmReleaseSustained(channel);
    c->modulation = 0;
    c->expression = 0x7F;
    c->bendLow = 0;
    c->bendHigh = 0x40;
    MarkChannelNotes(channel, 0xC1);
}

/* 0x3B51..0x3B9F: the controllers 0x70, 0x71 and 0x72, and the 0xB0 handler's other controllers. */
static void ControlChange(int channel, int controller, int value)
{
    FmChannel *c = &g_fm.channel[channel];
    switch (controller) {
    case 0x72:                                  /* the bank of the next program change */
        c->nextBank = (unsigned char)value;
        return;
    case 0x70:                                  /* the bank of the channel */
        c->bank = (unsigned char)value;
        return;
    case 0x71: {                                /* protects (value 0x40 or more) or frees the channel's timbre */
        int slot = c->timbre;
        if (slot == FM_NONE)
            return;
        g_fm.timbre[slot].flags &= 0xBF;
        if (FM_SIGNED8(value) >= 0x40)          /* the original's compare is signed (jl) */
            g_fm.timbre[slot].flags |= 0x40;
        return;
    }
    case 1:                                     /* modulation: the 0x20 registers */
        c->modulation = (unsigned char)value;
        MarkChannelNotes(channel, 0x80);
        return;
    case 7:                                     /* volume: the 0x40 registers */
        c->volume = (unsigned char)value;
        MarkChannelNotes(channel, 0x40);
        return;
    case 0x0B:                                  /* expression: the 0x40 registers */
        c->expression = (unsigned char)value;
        MarkChannelNotes(channel, 0x40);
        return;
    case 0x0A:                                  /* pan: the feedback and connection register */
        c->pan = (unsigned char)value;
        MarkChannelNotes(channel, 0x08);
        return;
    case 0x40:                                  /* sustain pedal; released when it goes up (a signed compare, jl) */
        c->sustain = (unsigned char)value;
        if (FM_SIGNED8(value) < 0x40)
            FmReleaseSustained(channel);
        return;
    case 0x79:
        ResetControllers(channel);
        return;
    case 0x7B:                                  /* all notes off of the channel */
        {
            int i;
            for (i = 0; i < FM_NOTES; i++) {
                FmNote *note = &g_fm.note[i];
                if (note->active == 1 && note->channel == channel)
                    FmNoteOff(channel, note->pitchKey);
            }
        }
        return;
    case 6:                                     /* data entry: the bend range */
        c->dataEntry = (unsigned char)value;
        return;
    default:
        return;
    }
}

/* 0x3AE5: one channel message. Status and data bytes are the bytes of the message (data2 is ignored for program
 * changes and channel pressure). Statuses the driver does not use do nothing.
 */
void FmChannelMessage(int status, int data1, int data2)
{
    int channel = status & 0x0F;
    int kind = status & 0xF0;
    int value = data1 & 0xFF;
    int second = data2 & 0xFF;
    FmChannel *c = &g_fm.channel[channel];
    switch (kind) {
    case STATUS_NOTE_OFF:
        FmNoteOff(channel, value);
        return;
    case STATUS_NOTE_ON:
        if (second == 0)
            FmNoteOff(channel, value);
        else
            FmNoteOn(channel, value, second);
        return;
    case STATUS_CONTROL:
        ControlChange(channel, value, second);
        return;
    case STATUS_PROGRAM:
        /* The program is bound to a timbre slot of the channel's bank; an unloaded timbre leaves the slot empty. */
        c->program = (unsigned char)value;
        {
            int slot = FmFindTimbre(c->nextBank, value);
            c->timbre = slot < 0 ? FM_NONE : (unsigned char)slot;
        }
        return;
    case STATUS_PITCH:
        c->bendLow = (unsigned char)value;
        c->bendHigh = (unsigned char)second;
        MarkChannelNotes(channel, 0x01);
        return;
    default:
        return;
    }
}

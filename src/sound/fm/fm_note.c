/* The notes: a note takes a timbre record, a voice (one, or two for the four-operator mode 3), and its registers.
 * FmNoteOn and FmNoteOff (0x39C0, 0x395D) find and free the note records; FmStartSimpleNote and FmStartMelodicNote (0x3882,
 * 0x37AE) copy a record's operator bytes; FmAllocateVoice, FmStealVoice and FmReleaseVoice (0x3016, 0x3687, 0x30B8) own the
 * voices; FmUpdateNote (0x3115) writes the registers of a note whose dirty bits are set.
 */
#include "fm_driver.h"
#include "sound/sound.h"

#define DIRTY_ALL 0xF9          /* a new note: 0x80, 0x40, 0x20, 0x10, 0x08 and 0x01 */
#define DIRTY_PITCH 0x01
#define DIRTY_FEEDBACK 0x08
#define DIRTY_WAVE 0x10
#define DIRTY_ENVELOPE 0x20
#define DIRTY_LEVEL 0x40
#define DIRTY_MODULATION 0x80
#define KEY_ON 0x20
#define RECORD_MELODIC 0x19     /* size word of a four-operator record: 25 bytes */
#define RECORD_SIMPLE 0x0E      /* size word of a two-operator record: 14 bytes */

/* Rounds a 16-bit two's complement value (as the driver's words are) and shifts it right, arithmetically. */
static int Wrap16(int value)
{
    unsigned int raw = (unsigned int)(value & 0xFFFF);
    return raw >= 0x8000 ? (int)raw - 65536 : (int)raw;
}

static int ShiftRight(int value, int count)
{
    if (value >= 0)
        return value >> count;
    return -((-value + (1 << count) - 1) >> count);
}

/* The steal key of a note: 16 bits at 0x19EC + 2 * note in the original, low byte first (FmDriver.memory). */
static unsigned int StealKeyOf(int note)
{
    const unsigned char *bytes = g_fm.memory + FM_MEMORY_STEAL + 2 * note;
    return (unsigned int)bytes[0] | ((unsigned int)bytes[1] << 8);
}

static void SetStealKey(int note, unsigned int key)
{
    unsigned char *bytes = g_fm.memory + FM_MEMORY_STEAL + 2 * note;
    bytes[0] = (unsigned char)(key & 0xFF);
    bytes[1] = (unsigned char)((key >> 8) & 0xFF);
}

/* 0x3882: the two-operator note, from the record's bytes 3..0xD: operator 0 is bytes 3..7 and operator 1 bytes 9..0xD.
 * The register values are the bytes; the level is the inverted attenuation, 6 bits.
 */
void FmStartSimpleNote(int si, const unsigned char *record)
{
    FmNote *note = &g_fm.note[si];
    note->bits = KEY_ON;
    note->mode = 0;
    note->sustain = 0xFFFF;
    note->priority = 0x7FFF;
    note->flags = record[8] & 1;
    note->feedbackBits[0] = record[8] & 0x0F;
    note->reg20[0][0] = record[3];
    note->ksl[0][0] = record[4] & 0xC0;
    note->tl[0][0] = (unsigned char)(~record[4] & 0x3F);
    note->reg60[0][0] = record[5];
    note->reg80[0][0] = record[6];
    note->regE0[0][0] = record[7];
    note->reg20[0][1] = record[9];
    note->ksl[0][1] = record[0x0A] & 0xC0;
    note->tl[0][1] = (unsigned char)(~record[0x0A] & 0x3F);
    note->reg60[0][1] = record[0x0B];
    note->reg80[0][1] = record[0x0C];
    note->regE0[0][1] = record[0x0D];
    note->feedback[0] = (unsigned char)(note->flags | 2);
    note->dirty = DIRTY_ALL;
}

/* 0x37AE: the four-operator note. The simple note of the first half runs first (0x3882); the second half (bytes
 * 0xE..0x18) is the secondary voice, and the feedback bytes come from the tables by the flags.
 */
void FmStartMelodicNote(int si, const unsigned char *record)
{
    FmNote *note = &g_fm.note[si];
    FmStartSimpleNote(si, record);
    note->mode = 3;
    note->flags |= (unsigned char)((record[8] & 0x80) >> 6);
    note->feedback[0] = g_fmLevelTable1[note->flags & 3];
    note->feedback[1] = g_fmLevelTable2[note->flags & 3];
    note->feedbackBits[1] = 0;
    note->reg20[1][0] = record[0x0E];
    note->ksl[1][0] = record[0x0F] & 0xC0;
    note->tl[1][0] = (unsigned char)(~record[0x0F] & 0x3F);
    note->reg60[1][0] = record[0x10];
    note->reg80[1][0] = record[0x11];
    note->regE0[1][0] = record[0x12];
    note->reg20[1][1] = record[0x14];
    note->ksl[1][1] = record[0x15] & 0xC0;
    note->tl[1][1] = (unsigned char)(~record[0x15] & 0x3F);
    note->reg60[1][1] = record[0x16];
    note->reg80[1][1] = record[0x17];
    note->regE0[1][1] = record[0x18];
}

/* 0x3016: gives a note a voice. A mode 3 note takes a pair of the percussion voices, both free; any other takes the
 * next free voice after the one found last. When there is none, FmStealVoice runs.
 */
void FmAllocateVoice(int si)
{
    FmNote *note = &g_fm.note[si];
    int voice = -1, channel = note->channel, count;
    if (note->mode == 3) {
        unsigned int position = g_fm.percussionRoundRobin;
        for (count = 0; count < 6; count++) {
            int candidate;
            position = (position + 1) & 0xFFFF;
            if (position == 6)
                position = 0;
            g_fm.percussionRoundRobin = position;
            candidate = g_fmPercussionVoice[position];
            if (FmOwner(candidate) != FM_NONE || FmSecondOwner(candidate) != FM_NONE)
                continue;
            voice = candidate;
            break;
        }
        if (voice < 0) {
            FmStealVoice();
            return;
        }
        note->voice = (unsigned char)voice;
        g_fm.channel[channel].notes++;
        FmOwner(voice) = (unsigned char)channel;
        FmSecondOwner(voice) = (unsigned char)channel;
    } else {
        unsigned int position = g_fm.voiceRoundRobin;
        for (count = 0; count < FM_VOICES; count++) {
            position = (position + 1) & 0xFFFF;
            if (position == FM_VOICES)
                position = 0;
            g_fm.voiceRoundRobin = position;
            if (FmOwner(position) == FM_NONE) {
                voice = (int)position;
                break;
            }
        }
        if (voice < 0) {
            FmStealVoice();
            return;
        }
        note->voice = (unsigned char)voice;
        g_fm.channel[channel].notes++;
        FmOwner(voice) = (unsigned char)channel;
    }
    note->dirty = DIRTY_ALL;
    FmUpdateNote(si);
}

/* 0x3687: frees a voice for a note that has none. Each sounding note has a steal key: its priority less the notes of
 * its channel (0 at least), or 0xFFFF when the channel's bank is 0x40 or more as a signed byte (jge at 0x36B4: banks
 * 0x40..0x7F; 0x80..0xFF are negative and keep the priority). The note with no voice and the largest
 * key takes the voice of the note with the smallest key (a stealable one for a mode 3 note). The search repeats for
 * as many sounding notes as there are, as the original does.
 */
void FmStealVoice(void)
{
    /* The words of the original's frame that the passes of one call share. The passes repeat the search, and a pass
     * keeps the values of the earlier passes when it finds none of its own: minNote is [bp-4], the voiced note of the
     * smallest key, and stealNote is [bp-8], the four-operator voiced note of the smallest key. -1 is a word that no pass
     * of this call has set (the original reads an undefined word there; see the manifest).
     */
    int sounding = 0, i, left;
    int minNote = -1, stealNote = -1;
    for (i = 0; i < FM_NOTES; i++) {
        FmNote *note = &g_fm.note[i];
        unsigned int key = 0xFFFF;
        unsigned int notes;
        if (!note->active)
            continue;
        sounding++;
        if (FM_SIGNED8(g_fm.channel[note->channel].bank) < 0x40) /* a signed compare (jge) in the original */
            key = note->priority;
        notes = g_fm.channel[note->channel].notes;
        SetStealKey(i, key >= notes ? key - notes : 0);
    }
    left = sounding;
    for (;;) {
        unsigned int best = 0, minKey = 0xFFFF, minStealable = 0xFFFF;
        int noVoice = -1, victim;
        FmNote *target;
        for (i = 0; i < FM_NOTES; i++) {
            FmNote *note = &g_fm.note[i];
            unsigned int key;
            if (!note->active)
                continue;
            key = StealKeyOf(i);
            if (note->voice == FM_NONE) {
                if (key >= best) {
                    best = key;
                    noVoice = i;
                }
                continue;
            }
            if (g_fmFourOpVoice[note->voice] != 0 && key <= minStealable) {
                minStealable = key;
                stealNote = i;
            }
            if (key <= minKey) {
                minKey = key;
                minNote = i;
            }
        }
        /* The original's exits. minNote is never unset here: a steal starts only when an owner is set, and an owner
         * belongs to a sounding note with a voice, so the first pass finds one. The check keeps the index valid.
         */
        if (best == 0 || best < minKey || minNote < 0 || noVoice < 0)
            return;
        target = &g_fm.note[noVoice];
        victim = minNote;
        if (target->mode == 3) {
            /* 0x3739 takes the victim from [bp-8]. Before this call has set it, the port takes the voiced note of the
             * smallest key instead (undefined in the original).
             */
            if (stealNote >= 0)
                victim = stealNote;
            if (g_fm.note[victim].mode != 3) {
                /* The partner of the victim's voice is released first: the first sounding note that has the
                 * voice of table 0x0C6A, indexed by the note record (the original reads it that way). When that
                 * note is the victim itself, the release below finds its voice gone.
                 */
                unsigned char partnerVoice = FmPartnerVoiceAt(victim);
                for (i = 0; i < FM_NOTES; i++) {
                    if (g_fm.note[i].active && g_fm.note[i].voice == partnerVoice) {
                        FmReleaseVoice(i);
                        break;
                    }
                }
            }
        }
        {
            /* 0x3766 reads the victim's voice after the partner release: FF when the victim released itself. The target
             * then has no voice, and its owners are written at owner[0xFF] (and owner[0x102] for mode 3): the heap bytes
             * 0xC5 and 0xC8 (FmOwner, FmSecondOwner).
             */
            unsigned char voice = g_fm.note[victim].voice;
            FmReleaseVoice(victim);
            target->voice = voice;
            g_fm.channel[target->channel].notes++;
            FmOwner(voice) = target->channel;
            if (target->mode == 3)
                FmSecondOwner(voice) = target->channel;
            target->dirty = DIRTY_ALL;
            FmUpdateNote(noVoice);
        }
        left--;
        if (left <= 0)
            return;
    }
}

/* 0x30B8: frees the voice of a note. The key-on bit goes and the note is updated (released); the voices and the
 * channel's count are released. A mode 0 or mode 3 note stops sounding.
 */
void FmReleaseVoice(int si)
{
    FmNote *note = &g_fm.note[si];
    int voice = note->voice;
    if (voice == FM_NONE)
        return;
    note->bits &= 0xDF;
    note->dirty |= DIRTY_PITCH;
    FmUpdateNote(si);
    g_fm.channel[note->channel].notes--;
    if (note->mode == 3)
        FmSecondOwner(voice) = FM_NONE;
    FmOwner(voice) = FM_NONE;
    note->voice = FM_NONE;
    if (note->mode == 3 || note->mode == 0)
        note->active = 0;
}

/* 0x39C0: a note-on of channel with key and velocity. A drum (channel 9) takes the timbre of bank 0x7F with the key.
 * The note takes the first free record; its voice comes from FmAllocateVoice.
 */
void FmNoteOn(int channel, int key, int velocity)
{
    int slot = g_fm.channel[channel].timbre;
    int freeNote;
    unsigned int offset, size;
    const unsigned char *record;
    FmNote *note;
    if (channel == FM_DRUM_CHANNEL) {
        slot = g_fm.drumMap[key & 0x7F];
        if (slot == FM_NONE) {
            int found = FmFindTimbre(FM_DRUM_BANK, key);
            slot = found < 0 ? FM_NONE : found;
            g_fm.drumMap[key & 0x7F] = (unsigned char)slot;
        }
    }
    if (slot == FM_NONE)
        return;
    offset = g_fm.timbre[slot].heapOffset;
    g_fm.stampCounter++;
    g_fm.timbre[slot].stamp = g_fm.stampCounter;
    for (freeNote = 0; freeNote < FM_NOTES; freeNote++)
        if (g_fm.note[freeNote].active == 0)
            break;
    if (freeNote == FM_NOTES)
        return;
    note = &g_fm.note[freeNote];
    record = FmHeapAt(offset);
    note->channel = (unsigned char)channel;
    note->key = (unsigned char)key;
    if (channel == FM_DRUM_CHANNEL) {
        note->transpose = 0;
        note->pitchKey = record[2];
    } else {
        note->transpose = (signed char)record[2];
        note->pitchKey = (unsigned char)key;
    }
    note->level = FmVelocityLevel(velocity);
    note->instrument = offset;
    note->active = 1;
    note->pendingOff = 0;
    size = record[0] | (record[1] << 8);
    if (size == RECORD_MELODIC)
        FmStartMelodicNote(freeNote, record);
    else if (size == RECORD_SIMPLE)
        FmStartSimpleNote(freeNote, record);
    else
        return;
    note->voice = FM_NONE;
    FmAllocateVoice(freeNote);
}

/* 0x395D: the note-off of channel and key. Each sounding note of them is released, or waits for the sustain pedal
 * (controller 64 at 0x40 or more). A mode 2 note only gets its flag.
 */
void FmNoteOff(int channel, int key)
{
    int i;
    for (i = 0; i < FM_NOTES; i++) {
        FmNote *note = &g_fm.note[i];
        if (note->active != 1 || note->key != key || note->channel != channel)
            continue;
        if (FM_SIGNED8(g_fm.channel[channel].sustain) >= 0x40) {   /* a signed compare (jge) in the original */
            note->pendingOff = 1;
        } else if (note->mode == 3 || note->mode == 0) {
            FmReleaseVoice(i);
            note->active = 0;
        } else {
            note->sustain = 1;
        }
    }
}

/* 0x3AAF: the notes that the sustain pedal held. Each waiting note of the channel gets the note-off of its pitch key. */
void FmReleaseSustained(int channel)
{
    int i;
    for (i = 0; i < FM_NOTES; i++) {
        FmNote *note = &g_fm.note[i];
        if (note->active == 0 || note->channel != channel || note->pendingOff == 0)
            continue;
        FmNoteOff(channel, note->pitchKey);
    }
}

/* The level scale of a note (0x3132..0x3155): the channel volume times its expression, then the note's velocity level,
 * each as the original rounds it: the high byte of the doubled product, and one more when it is not zero. The doubling
 * is a 16-bit shift (the bit that goes past 16 is lost), as the original's shl ax, 1 does.
 */
static int LevelScale(const FmNote *note)
{
    const FmChannel *channel = &g_fm.channel[note->channel];
    unsigned int a = ((((unsigned int)channel->volume * channel->expression) << 1) & 0xFFFF) >> 8;
    unsigned int b;
    a = a == 0 ? 0 : (a + 1) & 0xFF;
    b = ((((a * note->level) << 1) & 0xFFFF) >> 8) & 0xFF;
    return b == 0 ? 0 : (b + 1) & 0xFF;
}

/* The pitch of a note (0x35A0 to 0x3637): the bend of the channel, scaled by its data entry, is added to the note's
 * index (0..95, the key with its transposition, less 12), and the sum selects the frequency and the octave. Returns
 * the register 0xA0 value in the low byte and the high byte of 0xB0 without the key-on bit.
 */
static unsigned int PitchWord(const FmNote *note)
{
    const FmChannel *channel = &g_fm.channel[note->channel];
    int pitch = ((int)channel->bendHigh << 7) | channel->bendLow;
    int bend = ShiftRight(pitch - 0x2000, 5);
    int index = note->pitchKey + note->transpose - 12;
    int value, semitone, octave, block, frequency;
    unsigned int word;
    bend = Wrap16((int)bend * channel->dataEntry);
    while (index < 0)
        index += 12;
    while (index > 95)
        index -= 12;
    value = ShiftRight(Wrap16((int)bend + 256 * index + 8), 4);
    while (value < 0)
        value += 192;
    while (value > 0x5FF)
        value -= 192;
    semitone = FmSemitoneOf(value >> 4);
    octave = FmOctaveOf(value >> 4);
    /* The table holds signed words: the semitones 7 to 11 are negative, and a negative word moves up an octave. */
    frequency = Wrap16(g_fmFrequency[semitone][value & 0x0F]);
    block = octave - 1;
    if (frequency < 0)
        block++;
    if (block < 0) {
        block++;
        frequency = ShiftRight(frequency, 1);
    }
    word = (unsigned int)frequency & 0xFFFF;
    return (((unsigned int)block << 2 | ((word >> 8) & 3)) << 8) | (word & 0xFF);
}

/* One pass of 0x3115 over a voice: the registers of the note's dirty groups. first selects the secondary voice of a
 * mode 3 note (voice + 3, set 1, and no pitch).
 */
static void UpdateNotePass(FmNote *note, int levelScale, int first)
{
    FmChannel *channel = &g_fm.channel[note->channel];
    int set = first ? 1 : 0;
    int voice = first ? note->voice + 3 : note->voice;
    int slot1 = g_fmOperatorOp1[voice];
    int slot2 = g_fmOperatorOp2[voice];
    int feedback = note->feedback[set];

    if (note->dirty & DIRTY_MODULATION) {
        /* The original compares the modulation as a signed byte (jge), so 0x80 and up have no vibrato. */
        int vibrato = FM_SIGNED8(channel->modulation) >= 0x40 ? 0x40 : 0;
        FmWriteOperator(slot1, 0x20, note->reg20[set][0] | vibrato);
        FmWriteOperator(slot2, 0x20, note->reg20[set][1] | vibrato);
        note->dirty &= (unsigned char)~DIRTY_MODULATION;
    }
    if (note->dirty & DIRTY_LEVEL) {
        int op;
        for (op = 0; op < 2; op++) {
            unsigned int tl = note->tl[set][op];
            if (feedback & (1 << op))
                tl = (tl * (unsigned int)levelScale) / 127;
            FmWriteOperator(op == 0 ? slot1 : slot2, 0x40, ((~tl) & 0x3F) | note->ksl[set][op]);
        }
        note->dirty &= (unsigned char)~DIRTY_LEVEL;
    }
    if (note->dirty & DIRTY_ENVELOPE) {
        FmWriteOperator(slot1, 0x60, note->reg60[set][0]);
        FmWriteOperator(slot2, 0x60, note->reg60[set][1]);
        FmWriteOperator(slot1, 0x80, note->reg80[set][0]);
        FmWriteOperator(slot2, 0x80, note->reg80[set][1]);
        note->dirty &= (unsigned char)~DIRTY_ENVELOPE;
    }
    if (note->dirty & DIRTY_WAVE) {
        FmWriteOperator(slot2, 0xE0, note->regE0[set][1]);
        FmWriteOperator(slot1, 0xE0, note->regE0[set][0]);
        note->dirty &= (unsigned char)~DIRTY_WAVE;
    }
    if (note->dirty & DIRTY_FEEDBACK) {
        int fbBits = first ? 0 : note->feedbackBits[0];
        /* The connection bit is bit 1 of the flags for the secondary voice, bit 0 for the voice itself. */
        int connection = first ? (note->flags >> 1) & 1 : note->flags & 1;
        int value = connection | (fbBits & 0x0E) | 0x30;
        if (channel->pan <= 0x1B)
            value &= 0xEF;
        else if (channel->pan >= 0x64)
            value &= 0xDF;
        FmWriteVoice(voice, 0xC0, value);
        note->dirty &= (unsigned char)~DIRTY_FEEDBACK;
    }
    if (note->dirty & DIRTY_PITCH) {
        if (!first) {
            if (!(note->bits & KEY_ON)) {
                FmWriteVoice(voice, 0xB0, note->keyByte & 0xDF);
            } else {
                unsigned int word = PitchWord(note);
                FmWriteVoice(voice, 0xA0, word & 0xFF);
                note->keyByte = (unsigned char)(((word >> 8) & 0xFF) | note->bits);
                FmWriteVoice(voice, 0xB0, note->keyByte);
            }
        }
        note->dirty &= (unsigned char)~DIRTY_PITCH;
    }
}

/* 0x3115: the registers of a note. The four-operator bit of the voice goes to register 0x104 first; when it is
 * cleared, the partner voice's registers are reset. A mode 3 note runs its secondary voice first, then its voice,
 * with the same dirty bits.
 */
void FmUpdateNote(int si)
{
    FmNote *note = &g_fm.note[si];
    int voice = note->voice;
    int levelScale = 0;
    int mode3, bit;
    unsigned char shadow, saved;
    if (voice == FM_NONE)
        return;
    if (note->dirty & DIRTY_LEVEL)
        levelScale = LevelScale(note);
    mode3 = note->mode == 3;
    bit = g_fmFourOpBits[voice];
    shadow = g_fm.fourOpShadow;
    if (mode3) {
        shadow |= (unsigned char)bit;
        if (shadow != g_fm.fourOpShadow) {
            g_fm.fourOpShadow = shadow;
            FmWriteBank(1, 0x04, shadow);
        }
    } else {
        shadow &= (unsigned char)~bit;
        if (shadow != g_fm.fourOpShadow) {
            g_fm.fourOpShadow = shadow;
            FmWriteBank(1, 0x04, shadow);
            FmWriteOperator(g_fmPartnerSlot1[voice], 0x80, 0x0F);
            FmWriteOperator(g_fmPartnerSlot2[voice], 0x80, 0x0F);
            FmWriteVoice(g_fmPartnerVoice[voice], 0xB0, 0);
        }
    }
    saved = note->dirty;
    if (mode3) {
        UpdateNotePass(note, levelScale, 1);
        note->dirty = saved;
    }
    /* A mode 2 note (its pitch from table 0x16E6) is never started by the driver, so it has no branch here. */
    UpdateNotePass(note, levelScale, 0);
}

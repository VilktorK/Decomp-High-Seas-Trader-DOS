/* SOURCES: src/sound/fm/fm_chip.c src/sound/fm/fm_channel.c src/sound/fm/fm_files.c src/sound/fm/fm_note.c src/sound/fm/fm_synth.c src/sound/fm/fm_tables.c src/sound/fm/fm_timbre.c third_party/nuked-opl3/opl3.c src/platform/runtime/files.c */

/* Tests the FM driver against the original. For each case, tests/sound/fm_driver.py wrote the script (the install, the
 * timbre blocks, the queues and messages, the starts and shutdowns, with their ticks) and the output of the original
 * driver that the script makes in the emulator: the OPL3 register writes and the results of the calls. This test runs the
 * same script through the port, and checks that the writes and the results are the same, in the same order, at the same
 * ticks. The cases are the 20 files of original/MIDI and the synthetic cases, which cover what the files never send.
 * A heap command of a script gives the bytes of the timbre heap (from its base at 0x1A14), which the test compares too.
 *
 * It also checks the tables that the port computes against the driver file, and that a note sounds.
 *
 * Arguments: the output folder of fm_driver.py (cases.txt and the case files) and the original game folder, which the
 * driver file and the timbre file are read from. The missing-timbre cases use <output folder>/no-timbres as the game folder.
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "disk.h"
#include "runtime.h"
#include "sound/sound.h"
#include "sound/fm/fm_driver.h"

/* The disk functions of the portable platform, which fm_files.c and the game call: this test gives them with stdio. */
size_t DiskRead8(void *p, size_t size, size_t count, FILE *file)
{
    return fread(p, size, count, file);
}

#define NO_TIMBRES "no-timbres"
#define BIG_FOLDER "big"
#define LINE_SIZE 8192

/* One item of the output: 'W' a register write (a: register, b: value), 'R' a call result (a: the call code, b: the
 * result). Both are at tick.
 */
typedef struct {
    int kind;
    int tick;
    int a, b;
} Entry;

typedef enum {
    CMD_AT, CMD_INSTALL, CMD_MISSING, CMD_GAME, CMD_SILENT, CMD_START, CMD_SHUTDOWN, CMD_OPEN, CMD_DETECT,
    CMD_BLOCK, CMD_QUEUE, CMD_MESSAGE, CMD_STATUS, CMD_LOCK, CMD_NAME, CMD_HEAP
} CommandKind;

typedef struct {
    CommandKind kind;
    int tick;                  /* CMD_AT */
    int count;                  /* CMD_QUEUE */
    int a, b, c;                /* CMD_MESSAGE: status, data1, data2; CMD_STATUS: bank, patch; CMD_LOCK: bank, patch, flag;
                                 * CMD_HEAP: offset, count */
    unsigned char *bytes;       /* CMD_BLOCK and CMD_QUEUE: the bytes */
    unsigned int length;
} Command;

static Entry *g_entries;
static size_t g_entryCount, g_entryCapacity;
static int g_checks, g_failures;
static const char *g_missingFolder, *g_bigFolder;

static void Check(int ok, const char *what)
{
    g_checks++;
    if (!ok) {
        g_failures++;
        printf("FAILED: %s\n", what);
    }
}

static void Push(int kind, int tick, int a, int b)
{
    Entry *slot;
    if (g_entryCount == g_entryCapacity) {
        size_t capacity = g_entryCapacity ? g_entryCapacity * 2 : 4096;
        Entry *grown = realloc(g_entries, capacity * sizeof *grown);
        if (grown == NULL)
            return;
        g_entries = grown;
        g_entryCapacity = capacity;
    }
    slot = &g_entries[g_entryCount++];
    slot->kind = kind;
    slot->tick = tick;
    slot->a = a;
    slot->b = b;
}

static void Record(void *context, int tick, int reg, int value)
{
    (void)context;
    Push('W', tick, reg, value);
}

static int SilentStatus(void *context)
{
    (void)context;
    return 0xFF;
}

static int HexValue(int c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}

/* The bytes of a string of hex digits (white space is skipped). NULL when the text is not hex. */
static unsigned char *DecodeHex(const char *text, unsigned int *length)
{
    unsigned char *out = malloc(strlen(text) / 2 + 1);
    unsigned int n = 0, i;
    int high = -1;
    if (out == NULL)
        return NULL;
    for (i = 0; text[i] != '\0'; i++) {
        int v;
        if (isspace((unsigned char)text[i]))
            continue;
        v = HexValue((unsigned char)text[i]);
        if (v < 0) {
            free(out);
            return NULL;
        }
        if (high < 0) {
            high = v;
        } else {
            out[n++] = (unsigned char)(high * 16 + v);
            high = -1;
        }
    }
    if (high >= 0) {
        free(out);
        return NULL;
    }
    *length = n;
    return out;
}

/* Reads the script of a case: one command per line (see fm_driver.py). Returns 0 when the file cannot be read or a line
 * is not a command.
 */
static int ReadScript(const char *path, Command **commands, size_t *count)
{
    FILE *file = fopen(path, "r");
    char *line = malloc(LINE_SIZE);
    size_t capacity = 0;
    int ok = file != NULL && line != NULL;
    *commands = NULL;
    *count = 0;
    while (ok && fgets(line, LINE_SIZE, file) != NULL) {
        Command command;
        char word[16];
        int n = 0, n2 = 0;
        char *rest;
        Command *grown;
        if (strchr(line, '\n') == NULL && !feof(file)) {
            ok = 0;
            break;
        }
        if (sscanf(line, "%15s%n", word, &n) != 1)
            continue;
        rest = line + n;
        memset(&command, 0, sizeof command);
        if (strcmp(word, "at") == 0) {
            command.kind = CMD_AT;
            command.tick = strtol(rest, NULL, 10);
        } else if (strcmp(word, "install") == 0) {
            command.kind = CMD_INSTALL;
        } else if (strcmp(word, "missing") == 0) {
            command.kind = CMD_MISSING;
        } else if (strcmp(word, "game") == 0) {
            command.kind = CMD_GAME;
            ok = strncmp(rest, " " BIG_FOLDER, 1 + strlen(BIG_FOLDER)) == 0;
        } else if (strcmp(word, "name") == 0) {
            command.kind = CMD_NAME;
            command.bytes = DecodeHex(rest, &command.length);
            ok = command.bytes != NULL;
        } else if (strcmp(word, "silent") == 0) {
            command.kind = CMD_SILENT;
        } else if (strcmp(word, "start") == 0) {
            command.kind = CMD_START;
        } else if (strcmp(word, "shutdown") == 0) {
            command.kind = CMD_SHUTDOWN;
        } else if (strcmp(word, "open") == 0) {
            command.kind = CMD_OPEN;
        } else if (strcmp(word, "detect") == 0) {
            command.kind = CMD_DETECT;
        } else if (strcmp(word, "block") == 0) {
            command.kind = CMD_BLOCK;
            command.bytes = DecodeHex(rest, &command.length);
            ok = command.bytes != NULL;
        } else if (strcmp(word, "queue") == 0) {
            command.kind = CMD_QUEUE;
            if (sscanf(rest, "%d %n", &command.count, &n2) != 1)
                ok = 0;
            else {
                command.bytes = DecodeHex(rest + n2, &command.length);
                ok = command.bytes != NULL;
            }
        } else if (strcmp(word, "message") == 0) {
            command.kind = CMD_MESSAGE;
            ok = sscanf(rest, "%d %d %d", &command.a, &command.b, &command.c) == 3;
        } else if (strcmp(word, "status") == 0) {
            command.kind = CMD_STATUS;
            ok = sscanf(rest, "%d %d", &command.a, &command.b) == 2;
        } else if (strcmp(word, "lock") == 0) {
            command.kind = CMD_LOCK;
            ok = sscanf(rest, "%d %d %d", &command.a, &command.b, &command.c) == 3;
        } else if (strcmp(word, "heap") == 0) {
            command.kind = CMD_HEAP;
            ok = sscanf(rest, "%d %d", &command.a, &command.b) == 2;
        } else {
            ok = 0;
        }
        if (!ok)
            break;
        if (*count == capacity) {
            capacity = capacity ? capacity * 2 : 64;
            grown = realloc(*commands, capacity * sizeof *grown);
            if (grown == NULL) {
                ok = 0;
                break;
            }
            *commands = grown;
        }
        (*commands)[(*count)++] = command;
    }
    free(line);
    if (file != NULL)
        fclose(file);
    return ok;
}

static void FreeScript(Command *commands, size_t count)
{
    size_t i;
    for (i = 0; i < count; i++)
        free(commands[i].bytes);
    free(commands);
}

/* Compares the entries the port made with the expected output of the case. The first difference is shown with the
 * entries before it.
 */
static int Compare(const char *path, const char *name)
{
    FILE *file = fopen(path, "r");
    char line[256];
    size_t index = 0;
    int ok = 1;
    if (file == NULL) {
        printf("FAILED: %s: no expected output\n", name);
        return 0;
    }
    while (ok && fgets(line, sizeof line, file) != NULL) {
        char kind;
        int tick;
        int a, b;
        const Entry *got;
        if (sscanf(line, " %c %d %d %d", &kind, &tick, &a, &b) != 4)
            continue;
        got = index < g_entryCount ? &g_entries[index] : NULL;
        if (got == NULL || got->kind != kind || got->tick != tick || got->a != a || got->b != b) {
            size_t from = index >= 4 ? index - 4 : 0, i;
            printf("FAILED: %s: entry %u differs: expected %c tick %d %d %d", name, (unsigned int)index, kind,
                   tick, a, b);
            if (got != NULL)
                printf(", got %c tick %d %d %d\n", got->kind, got->tick, got->a, got->b);
            else
                printf(", got nothing\n");
            for (i = from; i < index && i < g_entryCount; i++)
                printf("  before %u: %c tick %d %d %d\n", (unsigned int)i, g_entries[i].kind, g_entries[i].tick,
                       g_entries[i].a, g_entries[i].b);
            ok = 0;
        }
        index++;
    }
    fclose(file);
    if (ok && index != g_entryCount) {
        printf("FAILED: %s: %u entries, expected %u\n", name, (unsigned int)g_entryCount, (unsigned int)index);
        ok = 0;
    }
    return ok;
}

/* The caller's name for 0x501 (the script's name command): the bytes, as a NUL-terminated string. */
static void SetName(const unsigned char *bytes, unsigned int length)
{
    char *text = malloc(length + 1);
    if (text == NULL) {
        Check(0, "no memory for the name");
        return;
    }
    memcpy(text, bytes, length);
    text[length] = '\0';
    FmSetTimbreName(text);
    free(text);
}

static int RunCase(const char *folder, const char *original, const char *name)
{
    char path[1024];
    Command *commands = NULL;
    size_t count = 0, i;
    int tick = 0;
    int ok;
    snprintf(path, sizeof path, "%s/%s.script", folder, name);
    if (!ReadScript(path, &commands, &count)) {
        printf("FAILED: %s: no script, or a line that is not a command\n", name);
        FreeScript(commands, count);
        return 0;
    }
    g_entryCount = 0;
    RtSetGameFolder(original);
    FmSetStatusReader(NULL, NULL);
    for (i = 0; i < count; i++) {
        const Command *c = &commands[i];
        switch (c->kind) {
        case CMD_AT:
            while (tick < c->tick) {
                FmTick();
                tick++;
            }
            break;
        case CMD_INSTALL:
            tick = 0;
            FmStart(44100);
            break;
        case CMD_MISSING:
            RtSetGameFolder(g_missingFolder);
            break;
        case CMD_GAME:
            RtSetGameFolder(g_bigFolder);
            break;
        case CMD_SILENT:
            FmSetStatusReader(SilentStatus, NULL);
            break;
        case CMD_START:
            Push('R', tick, 0x305, FmDriverStart());
            break;
        case CMD_SHUTDOWN:
            Push('R', tick, 0x306, FmDriverShutdown());
            break;
        case CMD_OPEN:
            Push('R', tick, 0x501, FmOpenTimbreFile());
            break;
        case CMD_DETECT:
            Push('R', tick, 0x304, FmDetectChip());
            break;
        case CMD_BLOCK:
            Push('R', tick, 0x503, FmInstallTimbres(c->bytes, c->length));
            break;
        case CMD_QUEUE:
            Push('R', tick, 0x502, FmProcessMessages(c->bytes, c->length, c->count));
            break;
        case CMD_MESSAGE:
            FmMessage(c->a, c->b, c->c);
            break;
        case CMD_STATUS:
            Push('R', tick, 0x504, FmTimbreStatus(c->a, c->b));
            break;
        case CMD_LOCK:
            Push('R', tick, 0x505, FmSetTimbreLock(c->a, c->b, c->c));
            break;
        case CMD_NAME:
            SetName(c->bytes, c->length);
            break;
        case CMD_HEAP: {
            int at;
            for (at = c->a; at < c->a + c->b; at++) {
                if (at < 0 || at >= FM_HEAP_SIZE) {
                    Check(0, "heap bytes out of range");
                    break;
                }
                Push('H', tick, at, FmHeapAt(at)[0]);
            }
            break;
        }
        }
    }
    FreeScript(commands, count);
    snprintf(path, sizeof path, "%s/%s.expect", folder, name);
    ok = Compare(path, name);
    Check(ok, name);
    return ok;
}

/* The tables that the port computes must be the driver file's tables (manifest section 6). */
static void CheckTables(void)
{
    int s, v, p, k, ok;
    const unsigned char *image = g_fmImage;
    ok = 1;
    for (s = 0; s < 36; s++)
        ok = ok && FmOperatorOffset(s) == image[0x0BEC + s] && FmOperatorChip(s) == image[0x0C10 + s];
    Check(ok, "operator offsets and chips are the driver's 0xBEC and 0xC10 tables");
    ok = 1;
    for (v = 0; v < 21; v++)
        ok = ok && FmVoiceOffset(v) == image[0x0C34 + v] && FmVoiceChip(v) == image[0x0C46 + v];
    Check(ok, "voice offsets and chips are the driver's 0xC34 and 0xC46 tables");
    ok = 1;
    for (p = 0; p < 96; p++)
        ok = ok && FmOctaveOf(p) == image[0x090E + p] && FmSemitoneOf(p) == image[0x096E + p];
    Check(ok, "octaves and semitones are the driver's 0x90E and 0x96E tables");
    ok = 1;
    for (k = 0; k < 16; k++)
        ok = ok && FmVelocityLevel(8 * k) == image[0x0BB8 + k];
    Check(ok, "velocity levels are the driver's 0xBB8 table");
}

/* A note-on on channel 0 with the first timbre of the file must make sound. The block is one pair: patch 0, bank 0. */
static void CheckSound(void)
{
    static const unsigned char block[] = {'T', 'I', 'M', 'B', 0, 0, 0, 4, 1, 0, 0, 0};
    short frames[2 * 2000];
    int i, nonzero = 0;
    FmStart(48000);
    FmInstallTimbres(block, sizeof block);
    FmMessage(0xC0, 0, 0);
    FmMessage(0x90, 60, 100);
    FmFill(frames, 2000);
    for (i = 0; i < 2 * 2000; i++)
        nonzero += frames[i] != 0;
    Check(nonzero > 0, "a note sounds");
    FmMessage(0x80, 60, 0x40);
    FmDriverShutdown();
}

int main(int argc, char **argv)
{
    char path[1024], missing[1024], big[1024];
    FILE *list;
    char name[128];
    int failed = 0, cases = 0;
    if (argc < 3) {
        fprintf(stderr, "usage: fm_driver <output folder> <original folder>\n");
        return 2;
    }
    RtSetGameFolder(argv[2]);
    snprintf(missing, sizeof missing, "%s/%s", argv[1], NO_TIMBRES);
    g_missingFolder = missing;
    snprintf(big, sizeof big, "%s/%s", argv[1], BIG_FOLDER);
    g_bigFolder = big;
    FmStart(44100);
    Check(g_fm.started, "the driver starts from the original folder");
    CheckTables();
    CheckSound();
    FmSetWriteObserver(Record, NULL);
    snprintf(path, sizeof path, "%s/cases.txt", argv[1]);
    list = fopen(path, "r");
    if (list == NULL) {
        printf("FAILED: no %s\n", path);
        return 1;
    }
    while (fgets(name, sizeof name, list) != NULL) {
        name[strcspn(name, "\r\n")] = '\0';
        if (name[0] == '\0')
            continue;
        cases++;
        if (!RunCase(argv[1], argv[2], name))
            failed++;
    }
    fclose(list);
    free(g_entries);
    printf("%d cases, %d failed; %d checks, %d failed\n", cases, failed, g_checks, g_failures);
    return failed || g_failures ? 1 : 0;
}

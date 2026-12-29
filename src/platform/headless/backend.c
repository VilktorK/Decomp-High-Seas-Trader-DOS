/* The headless backend of the portable platform: no window and no sound device, and a virtual clock. The clock moves
 * only when the game calls the platform, with the times of tools/oracle/machine.py (docs/timing.md):
 *
 *   PlatformPoll          1 ms: the keyboard and mouse polls, and HW_IDLE()
 *   PlatformRetrace       0.1 ms, then the status: 1 in the last 1.2 ms of each 14.286 ms
 *   PlatformWait(n)       n ms: delay(n)
 *   PlatformMilliseconds  only reads the clock; RtClock polls first, as the original's clock read does
 *
 * An advance records the picture first, as machine.py does: when the screen or the palette differs from the last
 * recorded picture, pictures.txt gets a line with the number, the milliseconds before the advance, the CRC-32 of the
 * screen and of the palette, the CRC-32 of the registered globals (state.h) and the random seed. Then the clock moves,
 * and the replay's events that are due go to VgaInputEvent in their order, all in that advance. A timer tick that
 * falls inside the advance runs at its own time (VgaTimerTick), and the advances it makes move the clock only.
 *
 * With --sound the game finds a sound card, as with tools/oracle/sound.py. Then the Miles library has the timer, and each
 * advance runs the ticks and the block ends of the card at their own times (HstSoundRun). sound.txt gets a line for each
 * register write of the synthesizer and for each block that the card plays.
 *
 * The replay's end ends the program after pictures.txt is written. So does one virtual hour. A loop that never calls
 * the platform does not move the clock: on POSIX systems a timer checks once a second that the clock moved in the
 * last five seconds of processor time. If it did not, the program stops and names the place: the address of the
 * interrupted instruction on Linux x86-64, and the last platform call.
 */
#if defined(__linux__)
#define _GNU_SOURCE 1
#endif
#if defined(__unix__) || defined(__APPLE__)
#define HEADLESS_WATCHDOG 1
#endif
#if defined(HEADLESS_WATCHDOG) && !defined(_GNU_SOURCE)
#define _POSIX_C_SOURCE 200809L
#endif

#include <inttypes.h>
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef HEADLESS_WATCHDOG
#include <sys/time.h>
#include <unistd.h>
#endif
#if defined(__linux__) && defined(__x86_64__)
#include <ucontext.h>
#endif

#include "../hw.h"
#include "../platform.h"
#include "../runtime.h"
#include "../vga.h"
#include "../port/miles_port.h"
#include "sound/sound.h"
#include "sound/fm/fm_driver.h"
#include "state.h"

#define PICTURE_BYTES 64000u
#define PALETTE_BYTES 768u
#define POLL_MICROSECONDS 1000u
#define RETRACE_READ_MICROSECONDS 100u
#define FRAME_MICROSECONDS 14286u
#define RETRACE_MICROSECONDS 1200u
#define HOUR_MICROSECONDS 3600000000ull
#define WATCHDOG_SECONDS 5
/* The PIT divides 1193182 Hz by 65536: tick n comes n * 65536 / 1193182 seconds after the start. */
#define TICK_TIME(n) ((n) * 65536000000ull / 1193182u)
#define SEED_ADDRESS 0x97A7Cu       /* rand's seed in the original, RAND_SEED of tools/oracle/machine.py */
#define MOUSE_START_X 160           /* the pointer where machine.py starts it */
#define MOUSE_START_Y 100
#define CLICK_DOWN_MS 100u          /* a click: the button goes down after 100 ms and up after 300 ms */
#define CLICK_UP_MS 300u
#define TYPE_SPACING_MS 100u        /* a type line gives one character per 100 ms */

typedef enum {
    EVENT_MOVE,
    EVENT_DOWN,
    EVENT_UP,
    EVENT_KEY,
    EVENT_SET,
    EVENT_END
} EventKind;

typedef struct {
    uint64_t time;          /* milliseconds, as the replay gives them */
    size_t order;           /* the place in the replay: equal times keep their order */
    EventKind kind;
    int x;
    int y;
    int value;              /* the button bit for EVENT_DOWN and EVENT_UP, the key code for EVENT_KEY, the set
                             * line for EVENT_SET */
} ReplayEvent;

typedef struct {
    char *target;           /* the name, or the address as text */
    int width;              /* 1, 2 or 4 bytes */
    int64_t value;
} SetLine;

typedef struct {
    char *name;             /* upper case, as the replay gives it */
    char *path;
} FileLine;

typedef struct {
    const void *data;
    int elementSize;
    int count;
} StateBlock;

typedef struct {
    uint32_t address;
    char *name;
    unsigned char *data;
    size_t size;
} Global;

static StateBlock *g_states;
static size_t g_stateCount, g_stateCapacity;
static Global *g_globals;
static size_t g_globalCount, g_globalCapacity;
static unsigned char *g_imageData;
static unsigned char *(*g_imageByte)(size_t at);
static uint32_t g_imageBase;
static size_t g_imageSize;
/* --state N: the picture whose saved globals, screen and palette are written, as tools/oracle writes them. */
static long g_stateAt = -1;
static const char *g_stateFolder;

/* Whether width bytes at data lie in the image. */
static int InImage(const unsigned char *data, size_t width)
{
    return g_imageData != NULL && data >= g_imageData && data < g_imageData + g_imageSize
        && width <= (size_t)(g_imageData + g_imageSize - data);
}

static ReplayEvent *g_events;
static size_t g_eventCount, g_eventCapacity, g_nextEvent;
static SetLine *g_sets;
static size_t g_setCount, g_setCapacity;
static size_t *g_initialSets;
static size_t g_initialSetCount, g_initialSetCapacity;
static FileLine *g_files;
static size_t g_fileCount, g_fileCapacity;
static char **g_options;
static size_t g_optionCount, g_optionCapacity;
static char *g_replayDirectory;
static int g_replayLoaded;
static uint64_t g_replayTime;

/* The words of the line that is being read. They point into the text of the replay. */
static char **g_words;
static size_t g_wordCount, g_wordCapacity;

/* The clock and the pointer. g_advances counts the advances: the watchdog looks at it. */
static uint64_t g_us;
static volatile sig_atomic_t g_advances;
static uint64_t g_ticks;
static int g_inTick;
/* The microsecond that the sound hardware has reached. */
static uint64_t g_soundTime;
static int g_sound;
static FILE *g_soundOut;
static int g_mouseX = MOUSE_START_X;
static int g_mouseY = MOUSE_START_Y;
static int g_buttons;

/* The output. The last recorded picture is kept as bytes and as checksums. */
static FILE *g_out;
static unsigned g_lines;
static int g_started;
static int g_recorded;
static unsigned char g_lastScreen[PICTURE_BYTES];
static unsigned char g_lastPalette[PALETTE_BYTES];
static uint32_t g_lastScreenCrc;
static uint32_t g_lastPaletteCrc;
static uint32_t g_crcTable[256];
static int g_crcReady;
static const char *volatile g_lastCall = "none";

static int ApplySet(const SetLine *line);
static const char *ReadSet(char **words, size_t count);

/* ---- helpers */

static void Fatal(const char *message)
{
    fprintf(stderr, "headless: %s\n", message);
    exit(1);
}

/* Room for one more item: items grow by doubling, from 16. */
static void *Reserve(void *items, size_t *capacity, size_t used, size_t size)
{
    size_t wanted;
    void *grown;

    if (used < *capacity)
        return items;
    wanted = *capacity ? 2 * *capacity : 16;
    grown = realloc(items, wanted * size);
    if (grown == NULL)
        Fatal("out of memory");
    *capacity = wanted;
    return grown;
}

static char *CopyText(const char *text, size_t length)
{
    char *copy = malloc(length + 1);

    if (copy == NULL)
        Fatal("out of memory");
    memcpy(copy, text, length);
    copy[length] = '\0';
    return copy;
}

/* A copy in upper case. Only the ASCII letters change, as in the emulator's upper(). */
static char *CopyUpper(const char *text)
{
    char *copy = CopyText(text, strlen(text));
    char *p;

    for (p = copy; *p != '\0'; p++)
        if (*p >= 'a' && *p <= 'z')
            *p = (char)(*p - 'a' + 'A');
    return copy;
}

static int HostIsLittleEndian(void)
{
    const unsigned short one = 1;

    return *(const unsigned char *)&one == 1;
}

/* The CRC-32 of zlib: crc32(bytes, crc) continues the checksum of the bytes before. */
static uint32_t Crc32(uint32_t crc, const unsigned char *bytes, size_t count)
{
    size_t i;

    if (!g_crcReady) {
        unsigned n, bit;

        for (n = 0; n < 256; n++) {
            uint32_t c = n;

            for (bit = 0; bit < 8; bit++)
                c = (c & 1u) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
            g_crcTable[n] = c;
        }
        g_crcReady = 1;
    }
    crc = ~crc & 0xFFFFFFFFu;
    for (i = 0; i < count; i++)
        crc = g_crcTable[(crc ^ bytes[i]) & 0xFFu] ^ (crc >> 8);
    return ~crc & 0xFFFFFFFFu;
}

/* The checksum of the registered globals, as little-endian bytes in the order of their registration. COPY gets the bytes. */
static uint32_t StateChecksum(FILE *copy)
{
    uint32_t crc = 0;
    size_t b, element, byte;
    unsigned char scalar[8];
    int little = HostIsLittleEndian();

    for (b = 0; b < g_stateCount; b++) {
        const StateBlock *block = &g_states[b];
        const unsigned char *bytes = block->data;
        size_t size = (size_t)block->elementSize;

        if (little || size == 1) {
            crc = Crc32(crc, bytes, size * (size_t)block->count);
            if (copy != NULL)
                fwrite(bytes, size, (size_t)block->count, copy);
            continue;
        }
        for (element = 0; element < (size_t)block->count; element++) {
            for (byte = 0; byte < size; byte++)
                scalar[byte] = bytes[element * size + size - 1 - byte];
            crc = Crc32(crc, scalar, size);
            if (copy != NULL)
                fwrite(scalar, size, 1, copy);
        }
    }
    return crc;
}

/* ---- the clock and the pictures */

static FILE *StateFile(const char *name)
{
    char path[1024];
    FILE *file;

    snprintf(path, sizeof path, "%s/%s", g_stateFolder, name);
    file = fopen(path, "wb");
    if (file == NULL)
        Fatal("--state: a file cannot be written");
    return file;
}

static void WriteState(void)
{
    FILE *file = StateFile("state.bin");
    size_t i;

    StateChecksum(file);
    fclose(file);
    if (g_imageData != NULL) {
        file = StateFile("data.bin");
        for (i = 0; i < g_imageSize; i++)
            fputc(*g_imageByte(i), file);
        fclose(file);
    }
    file = StateFile("low.bin");
    fwrite(g_lowMemory, 1, sizeof g_lowMemory, file);
    fclose(file);
    file = StateFile("screen.bin");
    fwrite(VGA_MEMORY, 1, PICTURE_BYTES, file);
    fclose(file);
    file = StateFile("palette.bin");
    fwrite(VgaPalette(), 1, PALETTE_BYTES, file);
    fclose(file);
}

/* One line of pictures.txt, unless the picture is the same as the last line's (the same checksums, as machine.py
 * compares them). The bytes are compared first: that is faster, and gives the same answer.
 */
static void Record(void)
{
    uint32_t screen, palette;

    if (g_out == NULL)
        return;
    if (g_recorded && memcmp(g_lastScreen, VGA_MEMORY, PICTURE_BYTES) == 0
        && memcmp(g_lastPalette, VgaPalette(), PALETTE_BYTES) == 0)
        return;
    screen = Crc32(0, VGA_MEMORY, PICTURE_BYTES);
    palette = Crc32(0, VgaPalette(), PALETTE_BYTES);
    if (g_recorded && screen == g_lastScreenCrc && palette == g_lastPaletteCrc)
        return;
    memcpy(g_lastScreen, VGA_MEMORY, PICTURE_BYTES);
    memcpy(g_lastPalette, VgaPalette(), PALETTE_BYTES);
    g_lastScreenCrc = screen;
    g_lastPaletteCrc = palette;
    g_recorded = 1;
    fprintf(g_out, "%u %u %08" PRIx32 " %08" PRIx32 " %08" PRIx32 " %08" PRIx32 "\n", g_lines,
            (unsigned)(g_us / 1000u), screen, palette, StateChecksum(NULL), (uint32_t)RtSeed());
    fflush(g_out);
    if ((long)g_lines == g_stateAt)
        WriteState();
    g_lines++;
}

static void Finish(int code, const char *reason)
{
    fprintf(stderr, "headless: %s, %u pictures, %u ms\n", reason, g_lines, (unsigned)(g_us / 1000u));
    PlatformStop();
    exit(code);
}

static void Deliver(int kind, int key)
{
    PlatformEvent event;

    event.kind = kind;
    event.x = g_mouseX;
    event.y = g_mouseY;
    event.buttons = g_buttons;
    event.key = key;
    VgaInputEvent(&event);
}

/* Hands every event that is due to the game, in order. The events of one advance come after the clock has moved. */
static void DeliverDue(void)
{
    while (g_nextEvent < g_eventCount && g_events[g_nextEvent].time * 1000u <= g_us) {
        const ReplayEvent *event = &g_events[g_nextEvent++];

        switch (event->kind) {
        case EVENT_MOVE:
            g_mouseX = event->x;
            g_mouseY = event->y;
            Deliver(PLATFORM_EVENT_MOVE, 0);
            break;
        case EVENT_DOWN:
            g_buttons |= event->value;
            Deliver(PLATFORM_EVENT_BUTTON, 0);
            break;
        case EVENT_UP:
            g_buttons &= ~event->value;
            Deliver(PLATFORM_EVENT_BUTTON, 0);
            break;
        case EVENT_KEY:
            Deliver(PLATFORM_EVENT_KEY, event->value);
            break;
        case EVENT_SET:
            if (!ApplySet(&g_sets[event->value]))
                Finish(1, "a set line cannot be applied");
            break;
        case EVENT_END:
            Finish(0, "end of the replay");
            break;
        }
    }
}

/* Runs the ticks up to TARGET, each at its own time: the BIOS's while the Miles library does not have the timer, else the
 * library's own and the block ends of the card. */
static void RunTicks(uint64_t target)
{
    for (;;) {
        uint64_t step = HstSoundNext();
        int plain = !HstMilesTimerHooked();

        if (plain) {
            while (TICK_TIME(g_ticks + 1) < g_soundTime)
                g_ticks++;
            step = TICK_TIME(g_ticks + 1) - g_soundTime;
        }
        if (g_soundTime + step > target)
            break;
        g_soundTime += step;
        if (g_us < g_soundTime)
            g_us = g_soundTime;
        g_inTick = 1;
        if (plain) {
            g_ticks++;
            VgaTimerTick();
        } else {
            HstSoundRun((unsigned int)step);
        }
        g_inTick = 0;
        Record();
    }
    HstSoundRun((unsigned int)(target - g_soundTime));
    g_soundTime = target;
}

/* Inside a timer tick, or while a sound driver has interrupts off, only the clock and the pictures move. */
static void Advance(uint64_t microseconds)
{
    uint64_t target = g_us + microseconds;

    g_advances++;
    Record();
    if (g_inTick || HstMilesInterruptsOff()) {
        g_us = target;
        return;
    }
    RunTicks(target);
    if (g_us < target)
        g_us = target;
    DeliverDue();
    if (g_us > HOUR_MICROSECONDS)
        Finish(1, "one virtual hour passed");
}

/* ---- the sound log, with the lines of tools/oracle/sound.py */

int HeadlessSound(void)
{
    return g_sound;
}

void HeadlessSoundBlock(const unsigned char *data, int size, int microseconds, int stereo)
{
    if (g_soundOut != NULL)
        fprintf(g_soundOut, "%" PRIu64 " dig %d %d %d %08x\n", g_us, size, microseconds, stereo,
                (unsigned)Crc32(0, data, (size_t)size));
}

static void LogRegister(void *context, int tick, int reg, int value)
{
    (void)context;
    (void)tick;
    if (g_soundOut != NULL)
        fprintf(g_soundOut, "%" PRIu64 " opl %03x %02x\n", g_us, (unsigned)reg, (unsigned)value);
}

/* ---- the watchdog (POSIX): stops a loop that does not call the platform */

#ifdef HEADLESS_WATCHDOG

static volatile sig_atomic_t g_watchedAdvances;
static volatile sig_atomic_t g_idleSeconds;

/* The report is written with write(2) and _exit: the loop may be in the middle of a library call. */
static void WriteText(const char *text)
{
    ssize_t written = write(2, text, strlen(text));

    (void)written;
}

static void WriteNumber(uint64_t value, unsigned base)
{
    char text[32];
    size_t at = sizeof text - 1;

    text[at] = '\0';
    do {
        unsigned digit = (unsigned)(value % base);

        text[--at] = (char)(digit < 10 ? '0' + digit : 'a' + digit - 10);
        value /= base;
    } while (value != 0);
    WriteText(text + at);
}

static void Report(void *context)
{
    WriteText("headless: no call that moves the clock for ");
    WriteNumber(WATCHDOG_SECONDS, 10);
    WriteText(" s of processor time. The loop is at ");
#if defined(__linux__) && defined(__x86_64__)
    if (context != NULL) {
        WriteText("0x");
        WriteNumber((uint64_t)((ucontext_t *)context)->uc_mcontext.gregs[REG_RIP], 16);
    } else {
        WriteText("an unknown address");
    }
#else
    (void)context;
    WriteText("an unknown address");
#endif
    WriteText(", after ");
    WriteText(g_lastCall);
    WriteText(" at ");
    WriteNumber((uint64_t)(g_us / 1000u), 10);
    WriteText(" ms of the game clock. Put HW_IDLE() into that loop (docs/timing.md).\n");
    _exit(2);
}

/* Once a second of processor time, so a busy computer does not stop a healthy run. Five with no advance stop it. */
static void OnSecond(int number, siginfo_t *info, void *context)
{
    sig_atomic_t idle;

    (void)number;
    (void)info;
    if (g_advances != g_watchedAdvances) {
        g_watchedAdvances = g_advances;
        g_idleSeconds = 0;
    } else {
        idle = g_idleSeconds + 1;
        g_idleSeconds = idle;
        if (idle >= WATCHDOG_SECONDS)
            Report(context);
    }
}

static void InstallWatchdog(void)
{
    static const struct itimerval second = { { 1, 0 }, { 1, 0 } };
    struct sigaction action;

    memset(&action, 0, sizeof action);
    action.sa_sigaction = OnSecond;
    action.sa_flags = SA_SIGINFO | SA_RESTART;
    sigemptyset(&action.sa_mask);
    g_watchedAdvances = g_advances;
    g_idleSeconds = 0;
    sigaction(SIGPROF, &action, NULL);
    setitimer(ITIMER_PROF, &second, NULL);
}

static void RemoveWatchdog(void)
{
    static const struct itimerval never = { { 0, 0 }, { 0, 0 } };
    struct sigaction action;

    setitimer(ITIMER_PROF, &never, NULL);
    memset(&action, 0, sizeof action);
    action.sa_handler = SIG_DFL;
    sigemptyset(&action.sa_mask);
    sigaction(SIGPROF, &action, NULL);
}

#else

static void InstallWatchdog(void)
{
}

static void RemoveWatchdog(void)
{
}

#endif

/* ---- the replay (the same reading as tools/oracle/replay_file.py) */

static int IsSpace(char c)
{
    return c == ' ' || c == '\t' || c == '\r' || c == '\v' || c == '\f';
}

/* Splits the line in place, as str.split() does: the words are the pieces between white space. */
static void SplitWords(char *line)
{
    char *p = line;

    g_wordCount = 0;
    while (*p != '\0') {
        while (*p != '\0' && IsSpace(*p))
            p++;
        if (*p == '\0')
            break;
        g_words = Reserve(g_words, &g_wordCapacity, g_wordCount, sizeof *g_words);
        g_words[g_wordCount++] = p;
        while (*p != '\0' && !IsSpace(*p))
            p++;
        if (*p != '\0')
            *p++ = '\0';
    }
}

static int ParseInt(const char *text, int *value)
{
    char *end;
    int64_t number;

    if (*text == '\0')
        return 0;
    number = strtoll(text, &end, 10);
    if (*end != '\0')
        return 0;
    *value = (int)number;
    return 1;
}

/* A time in milliseconds: digits only. The replay's negative times are refused. */
static int ParseTime(const char *text, uint64_t *value)
{
    uint64_t number = 0;
    const char *p = text;

    if (*p == '\0')
        return 0;
    for (; *p != '\0'; p++) {
        if (*p < '0' || *p > '9')
            return 0;
        number = number * 10 + (uint64_t)(*p - '0');
    }
    *value = number;
    return 1;
}

/* A set value, read as int(text, 0) reads it: decimal, or 0x hexadecimal. */
static int ParseValue(const char *text, int64_t *value)
{
    char *end;
    int64_t number;

    if (*text == '\0')
        return 0;
    number = strtoll(text, &end, 0);
    if (*end != '\0')
        return 0;
    *value = number;
    return 1;
}

/* Decodes one UTF-8 character at *text and moves past it. Returns 0 at the end of the text or for bad UTF-8. */
static int NextCodePoint(const unsigned char **text, uint32_t *code)
{
    const unsigned char *p = *text;
    uint32_t value;
    int extra, i;

    if (p[0] == '\0')
        return 0;
    if (p[0] < 0x80) {
        value = p[0];
        extra = 0;
    } else if ((p[0] & 0xE0) == 0xC0) {
        value = p[0] & 0x1Fu;
        extra = 1;
    } else if ((p[0] & 0xF0) == 0xE0) {
        value = p[0] & 0x0Fu;
        extra = 2;
    } else if ((p[0] & 0xF8) == 0xF0) {
        value = p[0] & 0x07u;
        extra = 3;
    } else {
        return 0;
    }
    for (i = 1; i <= extra; i++) {
        if ((p[i] & 0xC0) != 0x80)
            return 0;
        value = (value << 6) | (p[i] & 0x3Fu);
    }
    *text = p + 1 + extra;
    *code = value;
    return 1;
}

static void AddReplayEvent(uint64_t time, EventKind kind, int x, int y, int value)
{
    ReplayEvent *event;

    g_events = Reserve(g_events, &g_eventCapacity, g_eventCount, sizeof *g_events);
    event = &g_events[g_eventCount];
    event->time = time;
    event->order = g_eventCount;
    event->kind = kind;
    event->x = x;
    event->y = y;
    event->value = value;
    g_eventCount++;
}

/* The two events of an extended key: a 0, then the scan code. */
static void AddExtendedKey(uint64_t time, int code)
{
    AddReplayEvent(time, EVENT_KEY, 0, 0, 0);
    AddReplayEvent(time, EVENT_KEY, 0, 0, code);
}

/* A key name: the names of the replay's KEYS and EXTENDED tables, or one character. */
static const char *AddKey(const char *name, uint64_t time)
{
    static const struct {
        const char *name;
        int code;
    } plain[] = {{"enter", 13}, {"esc", 27}, {"space", 32}, {"backspace", 8}, {"tab", 9}};
    static const struct {
        const char *name;
        int code;
    } extended[] = {{"up", 72}, {"down", 80}, {"left", 75}, {"right", 77}, {"home", 71}, {"end_", 79},
                    {"pgup", 73}, {"pgdn", 81}, {"alt_x", 45}};
    const unsigned char *p = (const unsigned char *)name;
    uint32_t code;
    size_t i;
    char label[8];

    for (i = 0; i < sizeof plain / sizeof plain[0]; i++) {
        if (strcmp(name, plain[i].name) == 0) {
            AddReplayEvent(time, EVENT_KEY, 0, 0, plain[i].code);
            return NULL;
        }
    }
    for (i = 0; i < sizeof extended / sizeof extended[0]; i++) {
        if (strcmp(name, extended[i].name) == 0) {
            AddExtendedKey(time, extended[i].code);
            return NULL;
        }
    }
    for (i = 1; i <= 10; i++) {
        snprintf(label, sizeof label, "f%u", (unsigned)i);
        if (strcmp(name, label) == 0) {
            AddExtendedKey(time, 58 + (int)i);
            return NULL;
        }
    }
    if (!NextCodePoint(&p, &code) || *p != '\0')
        return "a key is a name from the table, or one character";
    AddReplayEvent(time, EVENT_KEY, 0, 0, (int)code);
    return NULL;
}

/* A type line: the words joined by one space, one character per 100 ms. */
static const char *AddText(char **words, size_t count)
{
    uint64_t index = 0;
    size_t i;

    for (i = 0; i < count; i++) {
        const unsigned char *p = (const unsigned char *)words[i];
        uint32_t code;

        if (i > 0) {
            AddReplayEvent(g_replayTime + TYPE_SPACING_MS * index, EVENT_KEY, 0, 0, ' ');
            index++;
        }
        while (*p != '\0') {
            if (!NextCodePoint(&p, &code))
                return "type needs UTF-8 text";
            AddReplayEvent(g_replayTime + TYPE_SPACING_MS * index, EVENT_KEY, 0, 0, (int)code);
            index++;
        }
    }
    return NULL;
}

/* An event line after its time: g_words[1] is the kind, the rest are its arguments. */
static const char *AddEventLine(void)
{
    char **rest = g_words + 2;
    size_t count = g_wordCount >= 2 ? g_wordCount - 2 : 0;
    const char *kind;
    int x = 0, y = 0, button = 1;

    if (g_wordCount < 2)
        return "an event needs a kind";
    kind = g_words[1];
    if (strcmp(kind, "set") == 0) {
        const char *problem = ReadSet(rest, count);

        if (problem != NULL)
            return problem;
        AddReplayEvent(g_replayTime, EVENT_SET, 0, 0, (int)(g_setCount - 1));
    } else if (strcmp(kind, "move") == 0) {
        if (count < 2 || !ParseInt(rest[0], &x) || !ParseInt(rest[1], &y))
            return "move needs two numbers";
        AddReplayEvent(g_replayTime, EVENT_MOVE, x, y, 0);
    } else if (strcmp(kind, "down") == 0 || strcmp(kind, "up") == 0) {
        button = (count >= 1 && strcmp(rest[0], "right") == 0) ? 2 : 1;
        AddReplayEvent(g_replayTime, strcmp(kind, "down") == 0 ? EVENT_DOWN : EVENT_UP, 0, 0, button);
    } else if (strcmp(kind, "click") == 0) {
        if (count < 2 || !ParseInt(rest[0], &x) || !ParseInt(rest[1], &y))
            return "click needs two numbers";
        button = (count == 3 && strcmp(rest[2], "right") == 0) ? 2 : 1;
        AddReplayEvent(g_replayTime, EVENT_MOVE, x, y, 0);
        AddReplayEvent(g_replayTime + CLICK_DOWN_MS, EVENT_DOWN, 0, 0, button);
        AddReplayEvent(g_replayTime + CLICK_UP_MS, EVENT_UP, 0, 0, button);
    } else if (strcmp(kind, "key") == 0) {
        if (count < 1)
            return "key needs a name";
        return AddKey(rest[0], g_replayTime);
    } else if (strcmp(kind, "type") == 0) {
        return AddText(rest, count);
    } else if (strcmp(kind, "shot") == 0) {
        /* A picture file: the headless build writes no PNG, so the line only has to be read. */
        if (count < 1)
            return "shot needs a name";
    } else if (strcmp(kind, "end") == 0) {
        AddReplayEvent(g_replayTime, EVENT_END, 0, 0, 0);
    } else {
        return "unknown kind of event";
    }
    return NULL;
}

/* Reads NAME KIND VALUE from three words into the list of set lines. */
static const char *ReadSet(char **words, size_t count)
{
    SetLine line;

    if (count < 3)
        return "set needs a name, a kind and a value";
    if (strcmp(words[1], "char") == 0)
        line.width = 1;
    else if (strcmp(words[1], "short") == 0)
        line.width = 2;
    else if (strcmp(words[1], "int") == 0)
        line.width = 4;
    else
        return "the kind of a set line is char, short or int";
    if (!ParseValue(words[2], &line.value))
        return "the value of a set line is not a number";
    line.target = CopyText(words[0], strlen(words[0]));
    g_sets = Reserve(g_sets, &g_setCapacity, g_setCount, sizeof *g_sets);
    g_sets[g_setCount++] = line;
    return NULL;
}

/* A set line without a time. */
static const char *AddSetLine(void)
{
    const char *problem = ReadSet(g_words + 1, g_wordCount - 1);

    if (problem != NULL)
        return problem;
    g_initialSets = Reserve(g_initialSets, &g_initialSetCapacity, g_initialSetCount, sizeof *g_initialSets);
    g_initialSets[g_initialSetCount++] = g_setCount - 1;
    return NULL;
}

/* The path of a file line: relative to the folder of the replay, as the emulator reads it. */
static char *JoinReplayPath(const char *word)
{
    size_t folder = g_replayDirectory ? strlen(g_replayDirectory) : 0;
    size_t size;
    char *path;

    if (word[0] == '/' || word[0] == '\\' || folder == 0)
        return CopyText(word, strlen(word));
    size = folder + strlen(word) + 2;
    path = malloc(size);
    if (path == NULL)
        Fatal("out of memory");
    snprintf(path, size, "%s/%s", g_replayDirectory, word);
    return path;
}

static const char *AddFileLine(void)
{
    FileLine line;

    if (g_wordCount < 3)
        return "file needs a name and a path";
    line.name = CopyUpper(g_words[1]);
    line.path = JoinReplayPath(g_words[2]);
    g_files = Reserve(g_files, &g_fileCapacity, g_fileCount, sizeof *g_files);
    g_files[g_fileCount++] = line;
    return NULL;
}

static const char *AddOptionLine(void)
{
    if (g_wordCount < 2)
        return "option needs a word";
    g_options = Reserve(g_options, &g_optionCapacity, g_optionCount, sizeof *g_options);
    g_options[g_optionCount++] = CopyText(g_words[1], strlen(g_words[1]));
    return NULL;
}

/* A line after the split. Returns NULL when it is read, or the reason it is not. */
static const char *ParseWords(void)
{
    if (strcmp(g_words[0], "set") == 0)
        return AddSetLine();
    if (strcmp(g_words[0], "file") == 0)
        return AddFileLine();
    if (strcmp(g_words[0], "option") == 0)
        return AddOptionLine();
    if (g_words[0][0] == '+') {
        uint64_t delta;

        if (!ParseTime(g_words[0] + 1, &delta))
            return "the time after + is not a number";
        g_replayTime += delta;
    } else if (!ParseTime(g_words[0], &g_replayTime)) {
        return "the time is not a number";
    }
    return AddEventLine();
}

static int ParseLine(const char *path, unsigned number, char *line)
{
    char *hash = strchr(line, '#');
    const char *problem;

    if (hash != NULL)
        *hash = '\0';
    SplitWords(line);
    if (g_wordCount == 0)
        return 1;
    problem = ParseWords();
    if (problem != NULL) {
        fprintf(stderr, "headless: %s:%u: %s\n", path, number, problem);
        return 0;
    }
    return 1;
}

static char *ReadWholeFile(const char *path)
{
    FILE *file = fopen(path, "rb");
    size_t capacity = 65536, used = 0, got;
    char *text;

    if (file == NULL)
        return NULL;
    text = malloc(capacity);
    if (text == NULL)
        Fatal("out of memory");
    for (;;) {
        if (capacity - used < 4096) {
            char *grown;

            capacity *= 2;
            grown = realloc(text, capacity);
            if (grown == NULL)
                Fatal("out of memory");
            text = grown;
        }
        got = fread(text + used, 1, capacity - used - 1, file);
        used += got;
        if (got == 0)
            break;
    }
    text[used] = '\0';
    if (ferror(file)) {
        fclose(file);
        free(text);
        return NULL;
    }
    fclose(file);
    return text;
}

/* The folder part of a path, without the separator. Empty for a name in the current folder. */
static char *DirectoryOf(const char *path)
{
    const char *p, *slash = NULL;

    for (p = path; *p != '\0'; p++)
        if (*p == '/' || *p == '\\')
            slash = p;
    return CopyText(path, slash != NULL ? (size_t)(slash - path) : 0);
}

static int CompareEvents(const void *first, const void *second)
{
    const ReplayEvent *a = first;
    const ReplayEvent *b = second;

    if (a->time != b->time)
        return a->time < b->time ? -1 : 1;
    if (a->order != b->order)
        return a->order < b->order ? -1 : 1;
    return 0;
}

static int LoadReplay(const char *path)
{
    char *text = ReadWholeFile(path);
    char *line;
    unsigned number = 0;

    if (text == NULL) {
        fprintf(stderr, "headless: cannot read the replay %s\n", path);
        return 0;
    }
    g_replayDirectory = DirectoryOf(path);
    g_replayLoaded = 1;
    line = text;
    while (line != NULL) {
        char *next = strchr(line, '\n');

        if (next != NULL) {
            *next = '\0';
            next++;
        }
        number++;
        if (!ParseLine(path, number, line)) {
            free(text);
            return 0;
        }
        line = next;
    }
    free(text);
    if (g_eventCount > 1)
        qsort(g_events, g_eventCount, sizeof *g_events, CompareEvents);
    return 1;
}

/* ---- set lines */

static Global *FindGlobalByName(const char *name)
{
    size_t i;

    for (i = 0; i < g_globalCount; i++)
        if (g_globals[i].name != NULL && strcmp(g_globals[i].name, name) == 0)
            return &g_globals[i];
    return NULL;
}

static Global *FindGlobalAt(uint32_t address, size_t width)
{
    Global *found = NULL;
    size_t i;

    /* The one that starts closest: a variable that holds pointers is longer here than in the original, so its range
     * can reach over its neighbours. */
    for (i = 0; i < g_globalCount; i++) {
        Global *global = &g_globals[i];

        size_t extent = global->size;

        /* A variable that holds pointers lies outside the image and is longer here: in the original a pointer is four
         * bytes, and an address behind that belongs to the next global. */
        if (g_imageData != NULL && !InImage(global->data, 1))
            extent = extent / sizeof(void *) * 4;
        if (address >= global->address && address - global->address + width <= extent
            && (found == NULL || global->address > found->address))
            found = global;
    }
    return found;
}

/* Writes the low width bytes of value where the original has them: in little-endian order, and on a big-endian host each
 * into its place in the scalar that it belongs to. */
static void StoreLittle(unsigned char *target, int64_t value, int width)
{
    uint64_t bits = (uint64_t)value;
    unsigned char bytes[4];
    int i;

    if (InImage(target, (size_t)width)) {
        for (i = 0; i < width; i++)
            *g_imageByte((size_t)(target - g_imageData) + (size_t)i) = (unsigned char)((bits >> (8 * i)) & 0xFFu);
        return;
    }

    for (i = 0; i < width; i++)
        bytes[i] = (unsigned char)((bits >> (8 * i)) & 0xFFu);
    for (i = 0; i < width; i++)
        target[HostIsLittleEndian() ? i : width - 1 - i] = bytes[i];
}

/* *NAME[INDEX]+OFFSET: the variable NAME holds pointers, of the host's size here and 4 bytes in the original. */
static int ApplyPointerSet(const SetLine *line)
{
    const char *start = line->target + 1;
    size_t length = strcspn(start, "[+");
    const char *rest = start + length;
    unsigned long index = 0, offset;
    Global *global;
    unsigned char *pointer;
    char *name;
    char *end;

    if (*rest == '[') {
        index = strtoul(rest + 1, &end, 10);
        rest = *end == ']' ? end + 1 : "";
    }
    if (*rest != '+') {
        fprintf(stderr, "headless: set %s: the form is *NAME[INDEX]+OFFSET\n", line->target);
        return 0;
    }
    offset = strtoul(rest + 1, &end, 10);
    name = CopyText(start, length);
    global = FindGlobalByName(name);
    free(name);
    if (*end != '\0' || global == NULL || (index + 1) * sizeof pointer > global->size) {
        fprintf(stderr, "headless: set %s: no registered pointer of that name and index\n", line->target);
        return 0;
    }
    memcpy(&pointer, global->data + index * sizeof pointer, sizeof pointer);
    if (pointer == NULL) {
        fprintf(stderr, "headless: set %s: the pointer is null\n", line->target);
        return 0;
    }
    StoreLittle(pointer + offset, line->value, line->width);
    return 1;
}

/* One set line. Returns 0 when it cannot be applied. */
static int ApplySet(const SetLine *line)
{
    Global *global;
    uint32_t address;
    char *end;

    if (line->target[0] == '*')
        return ApplyPointerSet(line);
    global = FindGlobalByName(line->target);
    if (global != NULL) {
        if ((size_t)line->width > global->size && !InImage(global->data, (size_t)line->width)) {
            fprintf(stderr, "headless: set %s: the global is smaller than the kind\n", line->target);
            return 0;
        }
        StoreLittle(global->data, line->value, line->width);
        return 1;
    }
    address = (uint32_t)strtoul(line->target, &end, 16);
    if (*line->target == '\0' || *end != '\0') {
        fprintf(stderr, "headless: set %s: no global of that name is registered\n", line->target);
        return 0;
    }
    if (address == SEED_ADDRESS) {
        if (line->width != 4) {
            fprintf(stderr, "headless: set 0x97A7C: the seed is an int\n");
            return 0;
        }
        RtSrand((unsigned)((uint64_t)line->value & 0xFFFFFFFFu));
        return 1;
    }
    global = FindGlobalAt(address, (size_t)line->width);
    if (global == NULL && g_imageData != NULL && address >= g_imageBase
        && InImage(g_imageData + (address - g_imageBase), (size_t)line->width)) {
        StoreLittle(g_imageData + (address - g_imageBase), line->value, line->width);
        return 1;
    }
    if (global == NULL) {
        fprintf(stderr, "headless: set %s: no registered global covers that address\n", line->target);
        return 0;
    }
    StoreLittle(global->data + (address - global->address), line->value, line->width);
    return 1;
}

/* The set lines without a time, before the first instruction of the game. */
static int ApplySets(void)
{
    size_t i;

    for (i = 0; i < g_initialSetCount; i++)
        if (!ApplySet(&g_sets[g_initialSets[i]]))
            return 0;
    return 1;
}

/* ---- state.h */

void HeadlessAddState(const void *data, int elementSize, int count)
{
    StateBlock *block;

    if (elementSize != 1 && elementSize != 2 && elementSize != 4 && elementSize != 8)
        Fatal("HeadlessAddState: the element size must be 1, 2, 4 or 8");
    if (count < 0 || (count > 0 && data == NULL))
        Fatal("HeadlessAddState: the count is negative, or the data is missing");
    g_states = Reserve(g_states, &g_stateCapacity, g_stateCount, sizeof *g_states);
    block = &g_states[g_stateCount++];
    block->data = data;
    block->elementSize = elementSize;
    block->count = count;
}

void HeadlessAddAddress(uint32_t address, const char *name, void *data, int size)
{
    Global *global;

    if (data == NULL || size <= 0)
        Fatal("HeadlessAddAddress: a global needs its data and a size");
    g_globals = Reserve(g_globals, &g_globalCapacity, g_globalCount, sizeof *g_globals);
    global = &g_globals[g_globalCount++];
    global->address = address;
    global->name = name != NULL ? CopyText(name, strlen(name)) : NULL;
    global->data = data;
    global->size = (size_t)size;
}

void HeadlessSetImage(uint32_t base, void *data, unsigned char *(*byteAt)(size_t at), size_t size)
{
    g_imageData = data;
    g_imageByte = byteAt;
    g_imageBase = base;
    g_imageSize = size;
}

/* A DOS name in the form the emulator's find() gives: upper case, folders joined by "/", no drive, no "." parts. */
static int NormalizeDosName(const char *name, char *out, size_t size)
{
    const char *colon = strrchr(name, ':');
    const char *p = colon != NULL ? colon + 1 : name;
    size_t length = 0;

    out[0] = '\0';
    while (*p != '\0') {
        const char *start;
        size_t len, i;

        while (*p == '/' || *p == '\\')
            p++;
        start = p;
        while (*p != '\0' && *p != '/' && *p != '\\')
            p++;
        len = (size_t)(p - start);
        if (len == 0 || (len == 1 && start[0] == '.'))
            continue;
        if (length + len + 2 > size)
            return 0;
        if (length > 0)
            out[length++] = '/';
        for (i = 0; i < len; i++) {
            char c = start[i];

            out[length++] = (c >= 'a' && c <= 'z') ? (char)(c - 'a' + 'A') : c;
        }
        out[length] = '\0';
    }
    return 1;
}

const char *HeadlessReplayFile(const char *name)
{
    char key[256];
    size_t i;

    if (name == NULL || !NormalizeDosName(name, key, sizeof key))
        return NULL;
    for (i = 0; i < g_fileCount; i++)
        if (strcmp(g_files[i].name, key) == 0)
            return g_files[i].path;
    return NULL;
}

int HeadlessReplayOptionCount(void)
{
    return (int)g_optionCount;
}

const char *HeadlessReplayOption(int index)
{
    if (index < 0 || (size_t)index >= g_optionCount)
        return NULL;
    return g_options[index];
}

uint64_t HeadlessMicroseconds(void)
{
    return g_us;
}

/* The first 64 KB of the emulator's memory (tools/oracle/machine.py: segments and start_block): the descriptor table,
 * the program segment prefix and the environment. A ship whose picture is not loaded is drawn from these bytes. */
static void FillLowMemory(void)
{
    enum { GDT = 0x1000, PSP = 0x8000, ENVIRONMENT = 0x8200, TAIL = PSP + 0x81 };
    static const unsigned char descriptors[4][8] = {
        { 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x9B, 0xCF, 0x00 },     /* 0x08: code */
        { 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x93, 0xCF, 0x00 },     /* 0x10: data */
        { 0xFF, 0x00, 0x00, 0x80, 0x00, 0x93, 0x00, 0x00 },     /* 0x18: PSP */
        { 0xFF, 0x0F, 0x00, 0x82, 0x00, 0x93, 0x00, 0x00 },     /* 0x20: environment */
    };
    static const char environment[] = "PATH=C:\\\0\0\1\0C:\\HST.EXE";
    /* With sound, tools/oracle/sound.py asks the Miles library for its log. */
    static const char logged[] = "PATH=C:\\\0AIL_DEBUG=AIL.LOG\0AIL_SYS_DEBUG=1\0\0\1\0C:\\HST.EXE";
    size_t length = 0, i;

    memcpy(g_lowMemory + GDT + 8, descriptors, sizeof descriptors);
    g_lowMemory[PSP] = 0xCD;
    g_lowMemory[PSP + 1] = 0x20;
    g_lowMemory[PSP + 0x2C] = 0x20;
    for (i = 0; i < g_optionCount; i++) {
        g_lowMemory[TAIL + length++] = ' ';
        memcpy(g_lowMemory + TAIL + length, g_options[i], strlen(g_options[i]));
        length += strlen(g_options[i]);
    }
    g_lowMemory[PSP + 0x80] = (unsigned char)length;
    g_lowMemory[TAIL + length] = '\r';
    if (!g_sound) {
        memcpy(g_lowMemory + ENVIRONMENT, environment, sizeof environment);
        return;
    }
    memcpy(g_lowMemory + ENVIRONMENT, logged, sizeof logged);
    g_lowMemory[0x463] = 0xD4;                  /* the BIOS: the port of the display controller */
    g_lowMemory[0x464] = 0x03;
}

/* ---- platform.h */

int PlatformStart(int argc, char **argv)
{
    const char *replay = NULL;
    const char *folder = NULL;
    int i;

    g_lastCall = "PlatformStart";
    for (i = 1; i < argc; i++) {
        int isReplay = strcmp(argv[i], "--replay") == 0;
        int isOut = strcmp(argv[i], "--out") == 0;
        int isState = strcmp(argv[i], "--state") == 0;

        if (!isReplay && !isOut && !isState)
            continue;
        if (i + 1 >= argc) {
            fprintf(stderr, "headless: %s needs a value\n", argv[i]);
            return 0;
        }
        if (isReplay)
            replay = argv[++i];
        else if (isState)
            g_stateAt = strtol(argv[++i], NULL, 10);
        else
            folder = argv[++i];
    }
    if (replay != NULL && !LoadReplay(replay))
        return 0;
    for (i = 1; i < argc; i++)
        if (strcmp(argv[i], "--sound") == 0)
            g_sound = 1;
    FillLowMemory();
    g_stateFolder = folder != NULL ? folder : ".";
    if (folder != NULL) {
        size_t size = strlen(folder) + 32;
        char *path = malloc(size);

        if (path == NULL)
            Fatal("out of memory");
        snprintf(path, size, "%s/pictures.txt", folder);
        if (g_out != NULL)
            fclose(g_out);
        g_out = fopen(path, "wb");
        if (g_out == NULL) {
            fprintf(stderr, "headless: cannot write %s\n", path);
            free(path);
            return 0;
        }
        if (g_sound) {
            snprintf(path, size, "%s/sound.txt", folder);
            g_soundOut = fopen(path, "wb");
            FmSetWriteObserver(LogRegister, NULL);
        }
        free(path);
    }
    if (!ApplySets())
        return 0;
    g_us = 0;
    g_ticks = 0;
    g_inTick = 0;
    g_soundTime = 0;
    g_nextEvent = 0;
    g_mouseX = MOUSE_START_X;
    g_mouseY = MOUSE_START_Y;
    g_buttons = 0;
    g_recorded = 0;
    g_lines = 0;
    g_started = 1;
    InstallWatchdog();
    return 1;
}

void PlatformStop(void)
{
    if (g_started) {
        RemoveWatchdog();
        g_started = 0;
    }
    if (g_out != NULL) {
        fclose(g_out);
        g_out = NULL;
    }
    if (g_soundOut != NULL) {
        fclose(g_soundOut);
        g_soundOut = NULL;
    }
}

/* The picture is recorded at each advance, from VGA memory, so a show does nothing here. */
void PlatformShow(const unsigned char *pixels, const unsigned char *palette)
{
    (void)pixels;
    (void)palette;
}

/* Input comes through PlatformPoll, which hands each due event to VgaInputEvent. Nothing waits in this queue. */
int PlatformPollEvent(PlatformEvent *event)
{
    (void)event;
    return 0;
}

unsigned PlatformMilliseconds(void)
{
    return (unsigned)(g_us / 1000u);
}

void PlatformWait(unsigned milliseconds)
{
    g_lastCall = "PlatformWait";
    Advance((uint64_t)milliseconds * 1000u);
}

int PlatformFindGame(const char *folder)
{
    FILE *file;

    if (folder == NULL)
        folder = ".";
    RtSetGameFolder(folder);
    file = RtFopen("MAP.DAT", "rb");
    if (file == NULL) {
        fprintf(stderr, "The files of High Seas Trader are not in %s: start with --game <folder>\n", folder);
        return 0;
    }
    fclose(file);
    return 1;
}

/* No sound device: the sound hardware runs on the virtual clock (RunTicks). */
int PlatformStartAudio(int rate, void (*fill)(short *frames, int count))
{
    (void)rate;
    (void)fill;
    return 0;
}

void PlatformLockAudio(void)
{
}

void PlatformUnlockAudio(void)
{
}

/* ---- vga.h */

void PlatformPace(unsigned int microseconds, int polls)
{
    unsigned int polled = (unsigned int)polls * POLL_MICROSECONDS;

    g_lastCall = "PlatformPace";
    Advance(microseconds > polled ? microseconds - polled : 0);
}

void PlatformPoll(void)
{
    g_lastCall = "PlatformPoll";
    Advance(POLL_MICROSECONDS);
}

int PlatformRetrace(void)
{
    g_lastCall = "PlatformRetrace";
    Advance(RETRACE_READ_MICROSECONDS);
    return (g_us % FRAME_MICROSECONDS) >= FRAME_MICROSECONDS - RETRACE_MICROSECONDS;
}

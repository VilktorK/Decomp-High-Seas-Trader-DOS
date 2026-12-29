/* SOURCES: src/sound/mixer/mix.c src/sound/mixer/output.c */

/* Compares SoundMix, SoundOutputBuildBuffer and SoundClearBuildBuffer with the results that mixers.py took from the
 * original's code in Unicorn: every mixer routine, the mixes of MssMixSample for samples of each format, rate, volume
 * and pan, the output conversion of each format, slot and slot size, and the clear. Run as:
 *     mixers <vector folder> <original folder>
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sound/sound.h"
#include "sound/mixer/output.h"

#define VOLUMES 8
#define VOLUME_ENTRIES 512
#define PADDING 64          /* zero bytes after each source: a mix can end past the end of its source */
#define GUARD 8             /* int32 entries past each build buffer that must not change (the mixer.py GUARD) */
#define GUARD_INT 0x5EED1234
#define GUARD_BYTES 16      /* bytes past each clear buffer that must not change (the mixer.py GUARD_BYTES) */
#define REGION_PAD 128      /* bytes past the two slots of an output case (the mixer.py REGION_PAD) */

static char *g_next;
static int g_volumes[VOLUMES][VOLUME_ENTRIES];
static int g_cases;
static int g_failures;

static void Die(const char *message)
{
    fprintf(stderr, "mixers: %s\n", message);
    exit(1);
}

/* The next token of the vector file, or NULL at its end. */
static char *Token(void)
{
    char *start;

    while (*g_next != '\0' && isspace((unsigned char)*g_next))
        g_next++;
    if (*g_next == '\0')
        return NULL;
    start = g_next;
    while (*g_next != '\0' && !isspace((unsigned char)*g_next))
        g_next++;
    if (*g_next != '\0')
        *g_next++ = '\0';
    return start;
}

static char *Need(void)
{
    char *token = Token();

    if (token == NULL)
        Die("the vector file ends early");
    return token;
}

static unsigned int Unsigned(void)
{
    const char *token = Need();
    unsigned int value = 0;

    for (; *token != '\0'; token++) {
        if (*token < '0' || *token > '9')
            Die("a number of the vector file is wrong");
        value = value * 10u + (unsigned int)(*token - '0');
    }
    return value;
}

static int Signed(void)
{
    const char *token = Need();
    int negative = *token == '-';
    unsigned int value = 0;

    if (negative)
        token++;
    for (; *token != '\0'; token++) {
        if (*token < '0' || *token > '9')
            Die("a number of the vector file is wrong");
        value = value * 10u + (unsigned int)(*token - '0');
    }
    return negative ? -(int)value : (int)value;
}

static int HexDigit(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    Die("a hex digit of the vector file is wrong");
    return 0;
}

/* The next token as bytes of hex, bytes long ("-" for none). The buffer has PADDING zero bytes after the data. */
static unsigned char *HexBytes(size_t bytes)
{
    const char *token = Need();
    unsigned char *out = calloc(bytes + PADDING, 1);
    size_t i;

    if (out == NULL)
        Die("out of memory");
    if (bytes == 0)
        return out;
    if (strlen(token) != 2 * bytes)
        Die("a hex field of the vector file has the wrong length");
    for (i = 0; i < bytes; i++)
        out[i] = (unsigned char)(HexDigit(token[2 * i]) * 16 + HexDigit(token[2 * i + 1]));
    return out;
}

/* An int32 from four little-endian bytes, without relying on the sign representation of the host. */
static int LoadInt(const unsigned char *p)
{
    unsigned int u = (unsigned int)p[0] | ((unsigned int)p[1] << 8) | ((unsigned int)p[2] << 16) |
                     ((unsigned int)p[3] << 24);

    if (u <= 0x7FFFFFFFu)
        return (int)u;
    return -(int)(~u) - 1;
}

/* The next count int32 values, read from one hex token. */
static int *ReadInts(size_t count)
{
    unsigned char *bytes = HexBytes(count * 4);
    int *ints = calloc(count + 1, sizeof(int));
    size_t i;

    if (ints == NULL)
        Die("out of memory");
    for (i = 0; i < count; i++)
        ints[i] = LoadInt(bytes + 4 * i);
    free(bytes);
    return ints;
}

/* A build buffer of count int32 values from the next token, with GUARD entries after them that the mix must not
 * change. The buffer is allocated with room for one more guard-sized group, so the comparer itself never overruns it.
 */
static int *BuildWithGuard(size_t count)
{
    unsigned char *bytes = HexBytes(count * 4);
    int *ints = calloc(count + GUARD + 1, sizeof(int));
    size_t i;

    if (ints == NULL)
        Die("out of memory");
    for (i = 0; i < count; i++)
        ints[i] = LoadInt(bytes + 4 * i);
    for (i = count; i < count + GUARD; i++)
        ints[i] = GUARD_INT;
    free(bytes);
    return ints;
}

/* The bytes of the DMA region of an output case with slots of size bytes. */
static size_t RegionBytes(unsigned int size)
{
    return 2u * (size_t)size + REGION_PAD;
}

static void Failed(const char *kind, const char *label, const char *detail)
{
    g_failures++;
    if (g_failures <= 20)
        fprintf(stderr, "%s %s: %s\n", kind, label, detail);
}

/* V <index> <hex>: a volume table of VOLUME_ENTRIES int32 values. */
static void VolumeRecord(void)
{
    unsigned int index = Unsigned();
    unsigned char *bytes;
    size_t i;

    if (index >= VOLUMES)
        Die("a volume index is out of range");
    bytes = HexBytes(VOLUME_ENTRIES * 4);
    for (i = 0; i < VOLUME_ENTRIES; i++)
        g_volumes[index][i] = LoadInt(bytes + 4 * i);
    free(bytes);
}

/* R <label> <flags> <fraction> <fstep> <step0> <step1> <volume> <start> <end> <source> <count> <build> <srcout>
 * <buildout> <build after>: one call of SoundMix. The build after has count + GUARD entries.
 */
static void MixRecord(void)
{
    char *label = Need();
    int flags = Signed();
    unsigned int fraction = Unsigned();
    unsigned int fstep = Unsigned();
    unsigned int step0 = Unsigned();
    unsigned int step1 = Unsigned();
    unsigned int volume = Unsigned();
    unsigned int start = Unsigned();
    unsigned int end = Unsigned();
    unsigned char *source = HexBytes(end + 8);      /* and the bytes past the end, which a mix can read */
    unsigned int count = Unsigned();
    int *build = BuildWithGuard(count);
    unsigned int srcOffset = Unsigned();
    unsigned int buildOffset = Unsigned();
    int *expected = ReadInts(count + GUARD);
    const unsigned char *sourceOut = NULL;
    int *buildOut = NULL;
    unsigned int i;
    MixJob job;
    char detail[128];

    if (volume >= VOLUMES)
        Die("a volume index is out of range");
    job.flags = flags;
    job.source = source + start;
    job.sourceEnd = source + end;
    job.build = build;
    job.buildEnd = build + count;
    job.fraction = fraction;
    job.fractionStep = fstep;
    job.sourceStep[0] = step0;
    job.sourceStep[1] = step1;
    job.volume = g_volumes[volume];
    job.sourceOut = &sourceOut;
    job.buildOut = &buildOut;
    SoundMix(&job);
    g_cases++;

    if ((size_t)(sourceOut - source) != srcOffset || (size_t)(buildOut - build) != buildOffset) {
        sprintf(detail, "stopped at source %d and build %d, expected %u and %u",
                (int)(sourceOut - source), (int)(buildOut - build), srcOffset, buildOffset);
        Failed("mix", label, detail);
    }
    for (i = 0; i < count + GUARD; i++) {
        if (build[i] != expected[i]) {
            sprintf(detail, "entry %u is %d, expected %d", i, build[i], expected[i]);
            Failed("mix", label, detail);
            break;
        }
    }
    free(source);
    free(build);
    free(expected);
}

/* O <label> <format> <mode> <clip> <slot> <count> <size> <build> <dma before> <dma after>: SoundOutputBuildBuffer. The
 * DMA region is RegionBytes(size) bytes: slot 0 at its start, slot 1 at size, and the planes past them.
 */
static void OutputRecord(void)
{
    char *label = Need();
    int format = Signed();
    int mode = (int)Unsigned();
    int clip = (int)Unsigned();
    int slot = (int)Unsigned();
    int count = (int)Unsigned();
    unsigned int size = Unsigned();
    int channels = (mode == 2 || mode == 3) ? 2 : 1;
    size_t bytes = RegionBytes(size);
    int *build = ReadInts((size_t)count * channels);
    unsigned char *before = HexBytes(bytes);
    unsigned char *after = HexBytes(bytes);
    unsigned char *region = calloc(bytes + PADDING, 1);
    unsigned char *dma = region;
    OutputJob job;
    size_t i;
    char detail[128];

    if (region == NULL)
        Die("out of memory");
    memcpy(region, before, bytes);
    job.format = format;
    job.mode = mode;
    job.clip = clip;
    job.count = count;
    job.build = build;
    job.size = size;
    job.dma[0] = region;
    job.dma[1] = region + size;
    SoundOutputBuildBuffer(&job, slot);
    g_cases++;

    for (i = 0; i < bytes; i++) {
        if (dma[i] != after[i]) {
            sprintf(detail, "size %u, byte %u is %02x, expected %02x", size, (unsigned int)i, dma[i], after[i]);
            Failed("output", label, detail);
            break;
        }
    }
    free(before);
    free(after);
    free(region);
    free(build);
}

/* C <label> <bytes> <before> <after>: SoundClearBuildBuffer. The hex has bytes + GUARD_BYTES bytes: the guard after the
 * buffer must not change.
 */
static void ClearRecord(void)
{
    char *label = Need();
    unsigned int bytes = Unsigned();
    size_t total = bytes + GUARD_BYTES;
    unsigned char *before = HexBytes(total);
    unsigned char *after = HexBytes(total);
    int *build = calloc(total / 4 + 2, sizeof(int));
    unsigned char *view = (unsigned char *)build;
    char detail[128];

    if (build == NULL)
        Die("out of memory");
    memcpy(view, before, total);
    SoundClearBuildBuffer(build, bytes);
    g_cases++;
    if (memcmp(view, after, total) != 0) {
        sprintf(detail, "the buffer of %u bytes, or the %d bytes after it, differs", bytes, GUARD_BYTES);
        Failed("clear", label, detail);
    }
    free(before);
    free(after);
    free(build);
}

int main(int argc, char **argv)
{
    char path[4096];
    FILE *file;
    char *text;
    size_t capacity = 1 << 20, length = 0, got;
    char *kind;

    if (argc < 2)
        Die("usage: mixers <vector folder> <original folder>");
    snprintf(path, sizeof path, "%s/mixers.txt", argv[1]);
    file = fopen(path, "rb");
    if (file == NULL)
        Die("no vector file: run tests/sound/mixers.py first");
    text = malloc(capacity);
    if (text == NULL)
        Die("out of memory");
    while ((got = fread(text + length, 1, capacity - length - 1, file)) > 0) {
        length += got;
        if (length + 1 >= capacity) {
            capacity *= 2;
            text = realloc(text, capacity);
            if (text == NULL)
                Die("out of memory");
        }
    }
    fclose(file);
    text[length] = '\0';
    g_next = text;

    while ((kind = Token()) != NULL) {
        if (strcmp(kind, "V") == 0)
            VolumeRecord();
        else if (strcmp(kind, "R") == 0)
            MixRecord();
        else if (strcmp(kind, "O") == 0)
            OutputRecord();
        else if (strcmp(kind, "C") == 0)
            ClearRecord();
        else
            Die("an unknown record kind");
    }
    free(text);
    printf("%d cases, %d failed\n", g_cases, g_failures);
    return g_failures != 0;
}

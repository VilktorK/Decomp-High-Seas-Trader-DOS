/* SOURCES: src/platform/vga.c */
/* Tests of src/platform/vga.c. The palette writes and the mouse callback are compared with the original: tests/platform/vga.py
 * runs them in Unicorn and writes palette.txt and mouse.txt into the folder given as the first argument. The other
 * calls are checked directly. The second argument is the game folder; only the stop check passes it on.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hw.h"
#include "vga.h"

/* ---- what vga.c takes from the backend: a stub backend that delivers keys at scheduled polls */

static int g_retrace;
static int g_polls;
static int g_stopped;
static const int g_keyPoll[4] = {3, 5, 5, 9};
static const int g_keyValue[4] = {120, 0, 72, 27};

int PlatformRetrace(void)
{
    return g_retrace;
}

void PlatformPace(unsigned int microseconds, int polls)
{
    (void)microseconds;
    (void)polls;
}

void PlatformPoll(void)
{
    PlatformEvent event;
    int i;

    g_polls++;
    for (i = 0; i < 4; i++) {
        if (g_keyPoll[i] == g_polls) {
            event.kind = PLATFORM_EVENT_KEY;
            event.x = 0;
            event.y = 0;
            event.buttons = 0;
            event.key = g_keyValue[i];
            VgaInputEvent(&event);
        }
    }
}

void PlatformStop(void)
{
    g_stopped = 1;
}

/* ---- the game's mouse globals that its handler writes (names and types of data/symbols) */

unsigned short g_mouseEventMask;
short g_mouseDirty;
unsigned short g_mouseLeftUpUnk;
unsigned short g_mouseLeftDownUnk;
unsigned short g_mouseRightUpUnk;
unsigned short g_mouseRightDownUnk;
short g_mouseLeftUpLatchUnk;
short g_mouseRightDownLatchUnk;
short g_mouseLeftHeld;
short g_mouseRightHeld;
short g_mouseRightDownHeldUnk;
unsigned short g_mouseX;
unsigned short g_mouseY;
int g_mouseHandlerBusy;
short g_mouseScale = 2;

#define MOUSE_MOVE 1
#define MOUSE_LEFT_DOWN 2
#define MOUSE_LEFT_UP 4
#define MOUSE_RIGHT_DOWN 8
#define MOUSE_RIGHT_UP 16

/* What the game's HandleMouseEvent (0x6849C) does with a report of the driver. */
static void MouseHandler(unsigned short condition, unsigned short y, unsigned short buttons, unsigned short x)
{
    (void)buttons;

    if (g_mouseHandlerBusy != 0)
        return;
    g_mouseHandlerBusy = 1;
    g_mouseEventMask = condition;
    if (g_mouseScale == 2)
        g_mouseX = (unsigned short)(x >> 1);
    else
        g_mouseX = x;
    g_mouseY = y;
    if (g_mouseEventMask > MOUSE_MOVE) {
        g_mouseRightUpUnk = (unsigned short)(g_mouseEventMask & MOUSE_RIGHT_UP);
        g_mouseRightDownUnk = (unsigned short)(g_mouseEventMask & MOUSE_RIGHT_DOWN);
        g_mouseLeftUpUnk = (unsigned short)(g_mouseEventMask & MOUSE_LEFT_UP);
        g_mouseLeftDownUnk = (unsigned short)(g_mouseEventMask & MOUSE_LEFT_DOWN);
        if (g_mouseRightUpUnk != 0)
            g_mouseLeftUpLatchUnk = (g_mouseLeftUpUnk != 0) ? 1 : 0;
        if (g_mouseRightDownUnk != 0)
            g_mouseRightDownLatchUnk = (g_mouseLeftDownUnk != 0) ? 1 : 0;
        if (g_mouseRightDownUnk != 0)
            g_mouseRightHeld = 1;
        else if (g_mouseRightUpUnk != 0 && g_mouseRightHeld != 0)
            g_mouseRightHeld = 0;
        if (g_mouseLeftDownUnk != 0)
            g_mouseLeftHeld = 1;
        else if (g_mouseLeftUpUnk != 0 && g_mouseLeftHeld != 0)
            g_mouseLeftHeld = 0;
        if (g_mouseRightDownLatchUnk != 0)
            g_mouseRightDownHeldUnk = 1;
        else if (g_mouseLeftUpLatchUnk != 0 && g_mouseRightDownHeldUnk != 0)
            g_mouseRightDownHeldUnk = 0;
    }
    if (g_mouseEventMask == MOUSE_MOVE)
        g_mouseDirty = 1;
    g_mouseHandlerBusy = 0;
}

/* ---- checks */

static int g_failures;

#define CHECK(condition, text)                                   \
    do {                                                         \
        if (!(condition)) {                                      \
            fprintf(stderr, "FAIL line %d: %s\n", __LINE__, text); \
            g_failures++;                                        \
        }                                                        \
    } while (0)

static void MouseCall(int function, unsigned int cx, unsigned int dx, union REGS *out)
{
    union REGS in;

    memset(&in, 0, sizeof in);
    in.w.ax = (unsigned short)function;
    in.w.cx = (unsigned short)cx;
    in.w.dx = (unsigned short)dx;
    HwInterrupt(0x33, &in, out);
}

/* The palette writes of SetVgaPalette, replayed through the ports, end in the DAC that the original shows. */
static int CheckPalettePlayback(const char *folder)
{
    char path[1024];
    char line[8192];
    FILE *file;
    int cases = 0;

    snprintf(path, sizeof path, "%s/palette.txt", folder);
    file = fopen(path, "r");
    if (file == NULL) {
        fprintf(stderr, "cannot open %s\n", path);
        return 0;
    }
    while (fgets(line, sizeof line, file) != NULL) {
        int number, port, value, i;

        if (sscanf(line, "case %d", &number) == 1) {
            cases++;
        } else if (sscanf(line, "write %d %d", &port, &value) == 2) {
            HwOut(port, value);
        } else if (strncmp(line, "dac ", 4) == 0) {
            unsigned char expected[768];
            const unsigned char *shown = VgaPalette();
            const char *text = line + 4;

            for (i = 0; i < 768; i++) {
                char *end;

                expected[i] = (unsigned char)strtol(text, &end, 10);
                text = end;
            }
            for (i = 0; i < 768 && shown[i] == expected[i]; i++)
                ;
            if (i != 768)
                fprintf(stderr, "palette case %d: byte %d is %d, the original has %d\n", cases - 1, i, shown[i], expected[i]);
            CHECK(i == 768, "the DAC after the palette writes is the original's");
        }
    }
    fclose(file);
    return cases;
}

/* The mouse callback, run by the events of mouse.txt, leaves the same state in the game's globals as the original. */
static unsigned int GameStateValue(int index)
{
    switch (index) {
    case 0: return g_mouseEventMask;
    case 1: return (unsigned short)g_mouseDirty;
    case 2: return g_mouseX;
    case 3: return g_mouseY;
    case 4: return g_mouseLeftUpUnk;
    case 5: return g_mouseLeftDownUnk;
    case 6: return g_mouseRightUpUnk;
    case 7: return g_mouseRightDownUnk;
    case 8: return (unsigned short)g_mouseLeftUpLatchUnk;
    case 9: return (unsigned short)g_mouseRightDownLatchUnk;
    case 10: return (unsigned short)g_mouseLeftHeld;
    case 11: return (unsigned short)g_mouseRightHeld;
    case 12: return (unsigned short)g_mouseRightDownHeldUnk;
    default: return (unsigned int)g_mouseHandlerBusy;
    }
}

static int CheckMouseVectors(const char *folder)
{
    char path[1024];
    char line[1024];
    FILE *file;
    int events = 0;

    snprintf(path, sizeof path, "%s/mouse.txt", folder);
    file = fopen(path, "r");
    if (file == NULL) {
        fprintf(stderr, "cannot open %s\n", path);
        return 0;
    }
    while (fgets(line, sizeof line, file) != NULL) {
        char kind[16];
        int x, y, buttons;

        if (sscanf(line, "event %15s %d %d %d", kind, &x, &y, &buttons) == 4) {
            PlatformEvent event;

            event.kind = strcmp(kind, "move") == 0 ? PLATFORM_EVENT_MOVE : PLATFORM_EVENT_BUTTON;
            event.x = x;
            event.y = y;
            event.buttons = buttons;
            event.key = 0;
            VgaInputEvent(&event);
            events++;
        } else if (strncmp(line, "state ", 6) == 0) {
            const char *text = line + 6;
            int i;

            for (i = 0; i < 14; i++) {
                char *end;
                unsigned int expected = (unsigned int)strtoul(text, &end, 10);

                text = end;
                if (GameStateValue(i) != expected) {
                    fprintf(stderr, "mouse event %d: state %d is %u, the original has %u\n", events, i,
                            GameStateValue(i), expected);
                    g_failures++;
                    break;
                }
            }
        }
    }
    fclose(file);
    CHECK(events > 0, "mouse.txt holds events");
    return events;
}

static void CheckKeys(void)
{
    g_polls = 0;
    CHECK(VgaKeyPending() == 0 && g_polls == 1, "kbhit polls and finds no key");
    CHECK(VgaKeyPending() == 0 && g_polls == 2, "a second kbhit polls again");
    CHECK(VgaKeyPending() == 1 && g_polls == 3, "the key of poll 3 is pending");
    CHECK(VgaReadKey() == 120 && g_polls == 3, "getch returns the waiting key without polling");
    CHECK(VgaReadKey() == 0 && g_polls == 5, "getch polls until the key 0 arrives at poll 5");
    CHECK(VgaReadKey() == 72 && g_polls == 5, "the key after a 0 is the scan code 72");
    CHECK(VgaKeyPending() == 0 && g_polls == 6, "no key is waiting");
    HwIdle();
    HwIdle();
    HwIdle();
    CHECK(g_polls == 9, "HwIdle polls once");
    CHECK(VgaKeyPending() == 1 && g_polls == 10, "the key of poll 9 is pending");
    CHECK(VgaReadKey() == 27 && g_polls == 10, "getch returns the key 27");
}

static void CheckDac(void)
{
    unsigned char sevenRed;
    unsigned char sixRed;
    int red, green, blue;

    sixRed = VgaPalette()[3 * 6];                   /* what a read of register 6 gives, from the palette playback */
    HwOut(0x3C8, 5);
    HwOut(0x3C9, 10);
    HwOut(0x3C9, 20);
    HwOut(0x3C9, 0xFF);
    CHECK(VgaPalette()[15] == 10 && VgaPalette()[16] == 20 && VgaPalette()[17] == 63,
          "a DAC write takes 6 bits and stores three bytes");
    HwOut(0x3C7, 5);
    red = HwIn(0x3C9);
    green = HwIn(0x3C9);
    blue = HwIn(0x3C9);
    CHECK(red == 10 && green == 20 && blue == 63, "the DAC read gives the written values");
    CHECK(HwIn(0x3C9) == sixRed, "the DAC read goes on to the next register");
    sevenRed = VgaPalette()[3 * 7];
    HwOut(0x3C6, 0x05);
    CHECK(VgaPalette()[3 * 7] == 10 && VgaPalette()[3 * 7 + 1] == 20,
          "the pixel mask 5 shows register 5 at pixel 7");
    HwOut(0x3C6, 0xFF);
    CHECK(VgaPalette()[3 * 7] == sevenRed, "the pixel mask 0xFF shows register 7 again");
}

static void CheckStatusAndAttribute(void)
{
    g_retrace = 0;
    CHECK(HwIn(0x3DA) == 0, "the status is 0 outside the retrace");
    g_retrace = 1;
    CHECK(HwIn(0x3DA) == 9, "the status is 9 in the retrace");
    g_retrace = 0;
    HwOut(0x3C0, 0x14);
    HwOut(0x3C0, 0);
    HwOut(0x3C0, 0x20);
}

static void CheckVideo(void)
{
    union REGS in, out;

    memset(g_vgaMemory, 9, sizeof g_vgaMemory);
    memset(&in, 0, sizeof in);
    in.w.ax = 0x0013;
    HwInterrupt(0x10, &in, &out);
    CHECK(g_vgaMemory[0] == 0 && g_vgaMemory[63999] == 0, "mode 13h clears the picture");
    memset(g_vgaMemory, 4, sizeof g_vgaMemory);
    in.w.ax = 0x0003;
    HwInterrupt(0x10, &in, &out);
    CHECK(g_vgaMemory[7] == 0, "text mode clears the picture");
}

static void CheckPalettePointer(void)
{
    union REGS in, out;
    unsigned char buffer[768];
    const unsigned char *shown = VgaPalette();

    if (sizeof(unsigned char *) > sizeof(unsigned int)) {
        printf("vga: the palette read through int 10h is not tested on this host (wide pointers)\n");
        return;
    }
    memset(buffer, 0xEE, sizeof buffer);
    memset(&in, 0, sizeof in);
    in.w.ax = 0x1017;
    in.w.bx = 0;
    in.w.cx = 256;
    in.x.edx = (unsigned int)(size_t)buffer;        /* the address as the game passes it in EDX */
    HwInterrupt(0x10, &in, &out);
    CHECK(memcmp(buffer, shown, sizeof buffer) == 0, "the int 10h palette read gives the DAC");
}

static void CheckDpmi(void)
{
    union REGS in, out;

    memset(&in, 0, sizeof in);
    in.w.ax = 0x0600;
    HwInterrupt(0x31, &in, &out);
    CHECK(out.x.cflag == 0, "the DPMI lock succeeds");
}

static void TimerStub(void)
{
}

static void CheckVectors(void)
{
    HwVector vector = HwGetVector(0x1C);

    CHECK(vector == NULL, "the timer vector starts empty");
    HwSetVector(0x1C, TimerStub);
    CHECK(HwGetVector(0x1C) == TimerStub, "the timer vector keeps the handler");
    CHECK(HwGetVector(0x09) == NULL, "the keyboard vector is separate");
    HwSetVector(0x09, TimerStub);
    CHECK(HwGetVector(0x09) == TimerStub, "the keyboard vector keeps its handler");
    HwSetVector(0x1C, NULL);
    HwSetVector(0x09, NULL);
}

/* The steps of InitMouse: reset, bounds, position, the scale from the position, then the callback for mask 0x1F. */
static void InitMouseLikeTheGame(void)
{
    union REGS out;
    union REGS in;
    struct SREGS sregs;
    unsigned int number;

    MouseCall(0x0000, 0, 0, &out);
    CHECK(out.w.ax == 0xFFFF && out.w.bx == 2, "the mouse is installed with two buttons");
    MouseCall(0x0007, 0, 639, &out);
    MouseCall(0x0008, 0, 199, &out);
    MouseCall(0x0004, 320, 100, &out);
    MouseCall(0x0003, 0, 0, &out);
    CHECK(out.w.cx == 320 && out.w.dx == 100 && out.w.bx == 0, "the pointer is at 320, 100 with no button");
    g_mouseScale = (short)(out.w.cx / 160);
    CHECK(g_mouseScale == 2, "the scale of the pointer at x 320 is 2");
    number = HwRegisterHandler((void (*)(void))MouseHandler);
    CHECK(number == 1 && HwRegisterHandler((void (*)(void))MouseHandler) == 1, "the handler keeps its number");
    memset(&in, 0, sizeof in);
    memset(&sregs, 0, sizeof sregs);
    in.w.ax = 0x000C;
    in.w.cx = 0x1F;
    in.x.edx = number;
    sregs.es = 0;
    HwInterruptSegments(0x33, &in, &out, &sregs);
    g_mouseX = 160;
    g_mouseY = 100;
}

static void CheckMouseCalls(void)
{
    union REGS out;
    union REGS both;
    int polls = g_polls;

    MouseCall(0x0003, 0, 0, &out);
    CHECK(g_polls == polls + 1, "int 33h function 3 polls first");
    memset(&both, 0, sizeof both);
    both.w.ax = 0x0003;
    HwInterrupt(0x33, &both, &both);
    CHECK(both.w.cx == 320 && both.w.dx == 100, "a call with one register block for in and out");
    MouseCall(0x0004, 1000, 50, &out);
    MouseCall(0x0003, 0, 0, &out);
    CHECK(out.w.cx == 639 && out.w.dx == 50, "the position is kept within the bounds");
    MouseCall(0x0004, 320, 100, &out);
}

/* A port that the game does not use stops the program. The check runs this program again with "stop" and reads
 * the message that it leaves in the folder. */
/* sound.cfg: the game has a sound driver file for the cards 1 to 12 and 14, and the portable build has one card. */
static void CheckSoundCard(void)
{
    static const unsigned char pro2[5] = { 4, 1, 4, 1, 'D' };
    int card;

    for (card = 0; card < 256; card++) {
        const unsigned char other[5] = { (unsigned char)card, 7, 2, 3, 'D' };
        unsigned char setting[5];
        int hasSound = (card >= 1 && card <= 12) || card == 14;

        memcpy(setting, other, sizeof setting);
        HwSoundCard(setting);
        CHECK(memcmp(setting, hasSound ? pro2 : other, sizeof setting) == 0, "each card becomes the Sound Blaster Pro 2");
    }
}

static void CheckStopMessage(const char *program, const char *folder, const char *gameFolder)
{
    char command[2048];
    char path[1024];
    char text[256];
    FILE *file;
    int status;

    snprintf(command, sizeof command, "\"%s\" \"%s\" \"%s\" stop 2> \"%s/stop.txt\"", program, folder, gameFolder,
             folder);
    status = system(command);
    CHECK(status != 0, "the stop ends the program with an error");
    snprintf(path, sizeof path, "%s/stop.txt", folder);
    file = fopen(path, "r");
    if (file == NULL) {
        CHECK(0, "the stop leaves its message in the folder");
        return;
    }
    text[0] = '\0';
    if (fgets(text, sizeof text, file) == NULL)
        text[0] = '\0';
    fclose(file);
    CHECK(strstr(text, "read of port 0x60") != NULL, "the stop names the port and the access");
}

int main(int argc, char **argv)
{
    if (argc > 3 && strcmp(argv[3], "stop") == 0) {
        HwIn(0x60);                                 /* stops: the child of CheckStopMessage */
        return 3;
    }
    if (argc < 3) {
        fprintf(stderr, "usage: test folder game-folder\n");
        return 2;
    }
    CheckKeys();
    CHECK(CheckPalettePlayback(argv[1]) > 0, "palette.txt holds cases");
    CheckDac();
    CheckStatusAndAttribute();
    CheckVideo();
    CheckPalettePointer();
    CheckDpmi();
    CheckVectors();
    CheckMouseCalls();
    CheckSoundCard();
    InitMouseLikeTheGame();
    CHECK(CheckMouseVectors(argv[1]) > 0, "mouse.txt holds events");
    CheckStopMessage(argv[0], argv[1], argv[2]);
    if (g_failures) {
        printf("vga: %d checks failed\n", g_failures);
        return 1;
    }
    printf("vga: all checks pass\n");
    return 0;
}

/* The PC hardware that the game uses, as the portable platform emulates it: the VGA DAC and status ports, the
 * VGA picture, the BIOS video calls of int 10h, the DPMI lock of int 31h, the mouse driver of int 33h and the call of
 * the callback that the game installs, the keyboard behind getch and kbhit, and the interrupt vectors 0x1C
 * and 0x09.
 *
 * Only what the game and its library use is here. Any other port, interrupt function, mouse or keyboard event kind,
 * or vector stops the program with a message on stderr: the platform does not guess what the hardware would do.
 *
 * The clock, the events and the vertical retrace come from the backend: PlatformPoll delivers the events due and
 * advances the clock, PlatformRetrace tells whether the picture is in its vertical retrace.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hw.h"
#include "vga.h"

#define VGA_WIDTH 320
#define VGA_HEIGHT 200
#define DAC_BYTES 768
#define ATTRIBUTE_REGISTERS 32
#define KEY_QUEUE_SIZE 64
#define HANDLER_SLOTS 8

#define PORT_ATTRIBUTE 0x3C0
#define PORT_PIXEL_MASK 0x3C6
#define PORT_DAC_READ 0x3C7
#define PORT_DAC_WRITE 0x3C8
#define PORT_DAC_DATA 0x3C9
#define PORT_STATUS 0x3DA

#define VIDEO_INT 0x10
#define DPMI_INT 0x31
#define MOUSE_INT 0x33
#define TIMER_VECTOR 0x1C
#define KEYBOARD_VECTOR 0x09

/* The mouse driver works in units of 640 by 200: x is twice the picture's x (the game halves it when
 * g_mouseScale is 2). These are the values of the driver after a reset. */
#define MOUSE_MAX_X 639
#define MOUSE_MAX_Y 199
#define MOUSE_START_X 320
#define MOUSE_START_Y 100
#define MOUSE_BUTTONS_IN_DRIVER 2

/* The condition bits that the driver passes to the callback in AX. */
#define CONDITION_MOVE 1
#define CONDITION_LEFT_DOWN 2
#define CONDITION_LEFT_UP 4
#define CONDITION_RIGHT_DOWN 8
#define CONDITION_RIGHT_UP 16

/* ---- state */

unsigned char g_vgaMemory[VGA_WIDTH * VGA_HEIGHT];
unsigned char g_textMemory[4000];
/* The DOS memory below 64 KB (HW_NEAR). Zero, as the emulator's memory is there; the game's writes stay in it. */
unsigned char g_lowMemory[HW_LOW_LIMIT];
int g_leftSailTicks;
int g_leftCrewTotal;
int g_leftDateText;
int g_leftChartText;
int g_leftShipText;

int HwTextValue(const char *text)
{
    const unsigned char *bytes = (const unsigned char *)text;

    return (int)(bytes[0] | bytes[1] << 8 | bytes[2] << 16 | (unsigned int)bytes[3] << 24);
}

void HwSetTextValue(char *text, int value)
{
    int i;

    for (i = 0; i < 4; i++)
        text[i] = (char)((unsigned int)value >> 8 * i);
}

/* One constant that the game writes into, and its copy. */
typedef struct WrittenText {
    struct WrittenText *next;
    char *constant;
    char *copy;
} WrittenText;

static char *CopyOfText(const char *text)
{
    char *copy = malloc(strlen(text) + 1);

    if (copy == NULL) {
        fprintf(stderr, "vga: stop: out of memory\n");
        exit(1);
    }
    return strcpy(copy, text);
}

char *HwWritableText(const char *text)
{
    static WrittenText *first;
    WrittenText *entry;

    for (entry = first; entry != NULL; entry = entry->next)
        if (entry->copy == text || strcmp(entry->constant, text) == 0)
            return entry->copy;
    entry = malloc(sizeof *entry);
    if (entry == NULL) {
        fprintf(stderr, "vga: stop: out of memory\n");
        exit(1);
    }
    entry->constant = CopyOfText(text);
    entry->copy = CopyOfText(text);
    entry->next = first;
    first = entry;
    return entry->copy;
}

/* The bytes of sound.cfg: the number of the card (main in src/game/parts/p31CCE.c), and places in its lists of ports and
 * IRQs, then the DMA channel. SETUP writes these for a Sound Blaster Pro 2 at port 220h with IRQ 7 and DMA channel 1.
 * Numbers 0, 13 and those above 14 stand for no sound, which stays. */
void HwSoundCard(unsigned char *setting)
{
    static const unsigned char soundBlasterPro2[4] = { 4, 1, 4, 1 };

    if (setting[0] != 0 && setting[0] != 13 && setting[0] <= 14)
        memcpy(setting, soundBlasterPro2, sizeof soundBlasterPro2);
}

static const void **g_addresses;
static int g_addressCount, g_addressRoom;

/* DOS memory: paragraphs from segment 1000h on. A block's first paragraph holds its length, 0 when it is free. */
#define DOS_FIRST_SEGMENT 0x1000u
#define DOS_PARAGRAPHS 0x9000u
static unsigned char g_dosMemory[DOS_PARAGRAPHS * 16] __attribute__((aligned(16)));
static unsigned short g_dosLength[DOS_PARAGRAPHS];

static unsigned char g_dac[DAC_BYTES];          /* 6-bit red, green, blue of the 256 DAC registers */
static int g_dacWriteIndex;
static int g_dacWriteComponent;
static int g_dacReadIndex;
static int g_dacReadComponent;
static int g_pixelMask = 0xFF;
static unsigned char g_paletteShown[DAC_BYTES];

/* The attribute controller takes an index and then a value on port 0x3C0. Reading 0x3DA starts again at the index.
 * The picture is not drawn through the attribute palette (mode 13h takes the DAC index as it is), so the registers
 * are kept but do not change the output. */
static int g_attributeIndex;
static int g_attributeWantsValue;
static unsigned char g_attribute[ATTRIBUTE_REGISTERS];

static int g_keys[KEY_QUEUE_SIZE];
static int g_keyHead;
static int g_keyCount;

/* The driver's state. It starts as a reset leaves it: the pointer at the centre, no button, the full range. */
static struct {
    int x;                      /* driver units, 0 to 639 */
    int y;
    int buttons;                /* PLATFORM_BUTTON_LEFT and PLATFORM_BUTTON_RIGHT */
    int minX;
    int maxX;
    int minY;
    int maxY;
    void (*handler)(void);      /* the callback that int 33h function 0Ch installed, or NULL */
    unsigned int mask;
} g_mouse = {MOUSE_START_X, MOUSE_START_Y, 0, 0, MOUSE_MAX_X, 0, MOUSE_MAX_Y, NULL, 0};

static void (*g_handlers[HANDLER_SLOTS])(void);
static int g_handlerCount;
static HwVector g_vectors[2];                   /* 0x1C, then 0x09 */

/* ---- stops */

/* Stops the program: the game uses something that this platform does not emulate. */
static void StopWith(const char *what, unsigned int value)
{
    fprintf(stderr, "vga: stop: %s 0x%X is not emulated\n", what, value);
    exit(1);
}

static int ClampInt(int value, int low, int high)
{
    if (value < low)
        return low;
    if (value > high)
        return high;
    return value;
}

/* ---- the DAC and the attribute controller */

static void DacWrite(unsigned int value)
{
    g_dac[3 * g_dacWriteIndex + g_dacWriteComponent] = (unsigned char)(value & 0x3F);
    g_dacWriteComponent++;
    if (g_dacWriteComponent == 3) {
        g_dacWriteComponent = 0;
        g_dacWriteIndex = (g_dacWriteIndex + 1) & 0xFF;
    }
}

static unsigned int DacRead(void)
{
    unsigned int value = g_dac[3 * g_dacReadIndex + g_dacReadComponent];

    g_dacReadComponent++;
    if (g_dacReadComponent == 3) {
        g_dacReadComponent = 0;
        g_dacReadIndex = (g_dacReadIndex + 1) & 0xFF;
    }
    return value;
}

static void AttributeWrite(unsigned int value)
{
    if (g_attributeWantsValue) {
        g_attribute[g_attributeIndex] = (unsigned char)value;
        g_attributeWantsValue = 0;
    } else {
        g_attributeIndex = (int)(value & 0x1F);     /* bit 5 is the palette address source: the picture ignores it */
        g_attributeWantsValue = 1;
    }
}

/* ---- keys */

static void PushKey(int key)
{
    if (g_keyCount == KEY_QUEUE_SIZE)
        return;                                     /* a full buffer drops the key, as the BIOS buffer does */
    g_keys[(g_keyHead + g_keyCount) % KEY_QUEUE_SIZE] = key;
    g_keyCount++;
}

static int PopKey(void)
{
    int key = g_keys[g_keyHead];

    g_keyHead = (g_keyHead + 1) % KEY_QUEUE_SIZE;
    g_keyCount--;
    return key;
}

/* ---- the mouse */

/* The driver's report to the game: the callback runs when the condition is in the mask of int 33h function 0Ch. The
 * game's callback is a Watcom register function: it takes AX, DX, BX and CX as its four parameters. */
typedef void (*MouseCallback)(unsigned short mask, unsigned short y, unsigned short buttons, unsigned short x);

static void MouseReport(unsigned int condition)
{
    if (g_mouse.handler == NULL || (g_mouse.mask & condition) == 0)
        return;
    ((MouseCallback)g_mouse.handler)((unsigned short)condition, (unsigned short)g_mouse.y,
                                     (unsigned short)g_mouse.buttons, (unsigned short)g_mouse.x);
}

/* Moves the pointer to the position of an event. Returns 1 when it moved. */
static int MouseMoveTo(int x, int y)
{
    int newX = ClampInt(2 * x, g_mouse.minX, g_mouse.maxX);
    int newY = ClampInt(y, g_mouse.minY, g_mouse.maxY);
    int moved = newX != g_mouse.x || newY != g_mouse.y;

    g_mouse.x = newX;
    g_mouse.y = newY;
    return moved;
}

/* Sets the buttons of an event, and returns the condition bits of the buttons that changed. */
static unsigned int MouseSetButtons(int buttons)
{
    int now = buttons & (PLATFORM_BUTTON_LEFT | PLATFORM_BUTTON_RIGHT);
    int changed = g_mouse.buttons ^ now;
    unsigned int condition = 0;

    if (changed & PLATFORM_BUTTON_LEFT)
        condition |= (now & PLATFORM_BUTTON_LEFT) ? CONDITION_LEFT_DOWN : CONDITION_LEFT_UP;
    if (changed & PLATFORM_BUTTON_RIGHT)
        condition |= (now & PLATFORM_BUTTON_RIGHT) ? CONDITION_RIGHT_DOWN : CONDITION_RIGHT_UP;
    g_mouse.buttons = now;
    return condition;
}

static void MouseReset(union REGS *regs)
{
    g_mouse.x = MOUSE_START_X;
    g_mouse.y = MOUSE_START_Y;
    g_mouse.buttons = 0;
    g_mouse.minX = 0;
    g_mouse.maxX = MOUSE_MAX_X;
    g_mouse.minY = 0;
    g_mouse.maxY = MOUSE_MAX_Y;
    g_mouse.handler = NULL;
    g_mouse.mask = 0;
    regs->w.ax = 0xFFFF;                            /* installed */
    regs->w.bx = MOUSE_BUTTONS_IN_DRIVER;
}

/* int 33h function 0Ch: the handler is the number that HwRegisterHandler gave, in EDX; CX is the mask. */
static void MouseSetHandler(unsigned int number, unsigned int mask)
{
    if (number == 0 || number > (unsigned int)g_handlerCount)
        StopWith("mouse handler number", number);
    g_mouse.handler = g_handlers[number - 1];
    g_mouse.mask = mask & 0xFFFF;
}

static void MouseCall(union REGS *regs)
{
    switch (regs->w.ax) {
    case 0x0000:
        MouseReset(regs);
        break;
    case 0x0003:
        PlatformPoll();                             /* as the game's polls do: the clock moves 1 ms */
        regs->w.bx = (unsigned short)g_mouse.buttons;
        regs->w.cx = (unsigned short)g_mouse.x;
        regs->w.dx = (unsigned short)g_mouse.y;
        break;
    case 0x0004:
        g_mouse.x = ClampInt((int)regs->w.cx, g_mouse.minX, g_mouse.maxX);
        g_mouse.y = ClampInt((int)regs->w.dx, g_mouse.minY, g_mouse.maxY);
        break;
    case 0x0007:
        g_mouse.minX = (int)regs->w.cx;
        g_mouse.maxX = (int)regs->w.dx;
        break;
    case 0x0008:
        g_mouse.minY = (int)regs->w.cx;
        g_mouse.maxY = (int)regs->w.dx;
        break;
    case 0x000C:
        MouseSetHandler(regs->x.edx, regs->w.cx);
        break;
    default:
        StopWith("mouse function", regs->w.ax);
    }
}

/* ---- int 10h: the mode sets of the game, and the palette read of FadeOutPalette */

static void ReadPalette(union REGS *regs)
{
    unsigned int first = regs->w.bx;
    unsigned int count = regs->w.cx;
    unsigned char *target;
    unsigned int i;
    unsigned int part;

    if (regs->x.edx == 0 || regs->x.edx > (unsigned int)g_addressCount)
        StopWith("palette buffer number", regs->x.edx);
    target = (unsigned char *)g_addresses[regs->x.edx - 1];
    for (i = 0; i < count; i++)
        for (part = 0; part < 3; part++)
            target[3 * i + part] = g_dac[3 * ((first + i) & 0xFF) + part];
}

static void VideoCall(union REGS *regs)
{
    unsigned int ax = regs->w.ax;

    if ((ax >> 8) == 0 && ((ax & 0xFF) == 0x03 || (ax & 0xFF) == 0x13)) {
        memset(g_vgaMemory, 0, sizeof g_vgaMemory);   /* text mode 3 and mode 13h both clear the picture */
    } else if (ax == 0x1017) {
        ReadPalette(regs);
    } else {
        StopWith("video function", ax);
    }
}

/* ---- int 31h: the DPMI lock, and DOS memory. Every page is resident on this platform, so a lock always succeeds. */

void *HwDosMemory(unsigned int segment)
{
    if (segment < DOS_FIRST_SEGMENT || segment >= DOS_FIRST_SEGMENT + DOS_PARAGRAPHS)
        return NULL;
    return g_dosMemory + 16u * (segment - DOS_FIRST_SEGMENT);
}

/* First fit. The selector of a block is its segment. */
static void DosAllocate(union REGS *regs)
{
    unsigned int want = regs->w.bx, at = 0, run = 0, largest = 0;

    while (at < DOS_PARAGRAPHS) {
        if (g_dosLength[at] != 0) {
            at += g_dosLength[at];
            run = 0;
            continue;
        }
        at++;
        run++;
        if (run > largest)
            largest = run;
        if (want != 0 && run == want) {
            at -= want;
            g_dosLength[at] = (unsigned short)want;
            memset(g_dosMemory + 16u * at, 0, 16u * want);
            regs->x.eax = DOS_FIRST_SEGMENT + at;
            regs->x.edx = DOS_FIRST_SEGMENT + at;
            regs->x.cflag = 0;
            return;
        }
    }
    regs->x.eax = 8;                                    /* insufficient memory */
    regs->x.ebx = largest;
    regs->x.cflag = 1;
}

static void DpmiCall(union REGS *regs)
{
    unsigned int segment;

    switch (regs->w.ax) {
    case 0x0100:
        DosAllocate(regs);
        return;
    case 0x0101:
        segment = regs->w.dx;
        if (HwDosMemory(segment) != NULL)
            g_dosLength[segment - DOS_FIRST_SEGMENT] = 0;
        break;
    case 0x0600:
    case 0x0601:
        break;
    default:
        StopWith("DPMI function", regs->w.ax);
    }
    regs->x.cflag = 0;
}

/* ---- vectors */

static int VectorSlot(int number)
{
    if (number == TIMER_VECTOR)
        return 0;
    if (number == KEYBOARD_VECTOR)
        return 1;
    StopWith("interrupt vector", (unsigned int)number);
    return 0;
}

/* ---- the functions the backend and the game call */

/* One tick of the timer, 18.2 a second: the handler that the game installed on vector 0x1C runs the palette cycles
 * and fades. The backend calls this; nothing happens before the game installs its handler. */
void VgaTimerTick(void)
{
    if (g_vectors[0] != NULL)
        g_vectors[0]();
}

/* The byte of g_lowMemory for an address below HW_LOW_LIMIT (HW_NEAR); any other pointer is returned as it is. */
char *HwLowPointer(char *pointer)
{
    uintptr_t address = (uintptr_t)pointer;

    if (address < HW_LOW_LIMIT)
        return (char *)g_lowMemory + address;
    return pointer;
}

/* A register holds 32 bits: a buffer is passed as a number that stands for it. */
unsigned int HwRegisterAddress(const void *pointer)
{
    int i;

    for (i = 0; i < g_addressCount; i++)
        if (g_addresses[i] == pointer)
            return (unsigned int)i + 1;
    if (g_addressCount == g_addressRoom) {
        g_addressRoom = g_addressRoom ? 2 * g_addressRoom : 64;
        g_addresses = realloc(g_addresses, (size_t)g_addressRoom * sizeof *g_addresses);
        if (g_addresses == NULL) {
            fprintf(stderr, "vga: stop: out of memory\n");
            exit(1);
        }
    }
    g_addresses[g_addressCount] = pointer;
    g_addressCount++;
    return (unsigned int)g_addressCount;
}

unsigned int HwRegisterHandler(void (*handler)(void))
{
    int i;

    for (i = 0; i < g_handlerCount; i++)
        if (g_handlers[i] == handler)
            return (unsigned int)i + 1;
    if (g_handlerCount == HANDLER_SLOTS) {
        fprintf(stderr, "vga: stop: more than %d interrupt handlers are not emulated\n", HANDLER_SLOTS);
        exit(1);
    }
    g_handlers[g_handlerCount] = handler;
    g_handlerCount++;
    return (unsigned int)g_handlerCount;
}

HwVector HwGetVector(int number)
{
    return g_vectors[VectorSlot(number)];
}

void HwSetVector(int number, HwVector handler)
{
    g_vectors[VectorSlot(number)] = handler;
}

int HwIn(int port)
{
    switch (port) {
    case PORT_STATUS:
        g_attributeWantsValue = 0;                  /* reading the status register starts the attribute index again */
        return PlatformRetrace() ? 0x09 : 0x00;     /* bit 3: vertical retrace; bit 0 is set with it */
    case PORT_DAC_DATA:
        return (int)DacRead();
    default:
        StopWith("read of port", (unsigned int)port);
    }
    return 0;
}

void HwOut(int port, int value)
{
    unsigned int byte = (unsigned int)value & 0xFF;

    switch (port) {
    case PORT_ATTRIBUTE:
        AttributeWrite(byte);
        break;
    case PORT_PIXEL_MASK:
        g_pixelMask = (int)byte;
        break;
    case PORT_DAC_READ:
        g_dacReadIndex = (int)byte;
        g_dacReadComponent = 0;
        break;
    case PORT_DAC_WRITE:
        g_dacWriteIndex = (int)byte;
        g_dacWriteComponent = 0;
        break;
    case PORT_DAC_DATA:
        DacWrite(byte);
        break;
    default:
        StopWith("write to port", (unsigned int)port);
    }
}

int HwInterrupt(int number, union REGS *in, union REGS *out)
{
    union REGS regs;

    regs = *in;                                     /* in and out may be the same object */
    regs.x.cflag = 0;
    switch (number) {
    case VIDEO_INT:
        VideoCall(&regs);
        break;
    case DPMI_INT:
        DpmiCall(&regs);
        break;
    case MOUSE_INT:
        MouseCall(&regs);
        break;
    default:
        StopWith("interrupt", (unsigned int)number);
    }
    *out = regs;
    return (int)regs.x.eax;
}

int HwInterruptSegments(int number, union REGS *in, union REGS *out, struct SREGS *sregs)
{
    /* The game gives the handler's segment in ES. It is 0 here, since handlers are numbers, not addresses. */
    if (sregs->es != 0)
        StopWith("interrupt with segment ES", (unsigned int)number);
    return HwInterrupt(number, in, out);
}

void HwPace(unsigned int microseconds, int polls)
{
    PlatformPace(microseconds, polls);
}

/* The game waits for the mouse or a key in its loops: each pass polls the backend, so the clock moves and the events
 * come, as the polls of int 33h and of the keyboard do. */
void HwIdle(void)
{
#ifndef HST_HEADLESS
    PlatformPoll();
#endif
    /* The headless clock is the one of tools/oracle: it moves at the calls that the original makes, and this is
     * not one of them. */
}

/* One event makes one callback, with the condition bits of everything it changed, as the driver reports what came
 * together. A move event always reaches the callback (as in the oracle); a button event reports the move only when
 * the pointer moved, and nothing when nothing changed. */
void VgaInputEvent(const PlatformEvent *event)
{
    unsigned int condition = 0;

    switch (event->kind) {
    case PLATFORM_EVENT_MOVE:
        MouseMoveTo(event->x, event->y);
        condition = CONDITION_MOVE;
        break;
    case PLATFORM_EVENT_BUTTON:
        if (MouseMoveTo(event->x, event->y))
            condition |= CONDITION_MOVE;
        condition |= MouseSetButtons(event->buttons);
        break;
    case PLATFORM_EVENT_KEY:
        PushKey(event->key);
        return;
    case PLATFORM_EVENT_QUIT:
        PlatformStop();
        exit(0);
    default:
        StopWith("input event kind", (unsigned int)event->kind);
        return;
    }
    if (condition != 0)
        MouseReport(condition);
}

const unsigned char *VgaPalette(void)
{
    int pixel;
    int part;

    for (pixel = 0; pixel < 256; pixel++)
        for (part = 0; part < 3; part++)
            g_paletteShown[3 * pixel + part] = g_dac[3 * (pixel & g_pixelMask) + part];
    return g_paletteShown;
}

/* kbhit: polls first, so that the clock moves as the game's keyboard polls move it. */
int VgaKeyPending(void)
{
    PlatformPoll();
    return g_keyCount > 0;
}

/* getch: a key that is already waiting is returned at once; otherwise the platform polls until one arrives. */
int VgaReadKey(void)
{
    while (g_keyCount == 0)
        PlatformPoll();
    return PopKey();
}

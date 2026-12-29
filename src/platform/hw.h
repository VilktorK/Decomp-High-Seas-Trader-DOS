/* Hardware access for the game code. Game code uses only the HW_ macros, VGA_MEMORY and
 * HW_IDLE() from this header.
 *
 * Under Watcom 9.5 they are the DOS calls themselves: inp, outp, int386 and the VGA window at
 * 0xA0000. HW_IDLE() expands to nothing there, so the compiled code is the original's.
 * Elsewhere they call the Hw functions below, which the portable platform provides.
 * The Hw functions are declared outside Watcom only.
 */
#ifndef HST_PLATFORM_HW_H
#define HST_PLATFORM_HW_H

#ifdef __WATCOMC__

#include <conio.h>
#include <i86.h>
#include <dos.h>

#define HW_IN(port) inp(port)
#define HW_OUT(port, value) outp(port, value)
#define HW_INT(number, in, out) int386(number, in, out)
#define VGA_MEMORY ((char *)0xA0000)
/* Colour text memory: 25 rows of 80 pairs of character and attribute. */
#define TEXT_MEMORY ((char *)0xB8000)
/* The linear address of a buffer, as DPMI and int 10h take it in a register. */
#define HW_LINEAR(pointer) ((unsigned int)(pointer))
/* A pointer below 10000h as the game reads or writes it, such as a NULL picture plus an offset, or the music driver that a
 * game without a sound card does not have: the pointer itself. */
#define HW_NEAR(pointer) (pointer)
/* A cell of the sea map. The game reads and writes cells outside the map without a check. */
#define HW_SEA_CELL(x, y) g_seaMapRows[x][y]
/* The flat address of the DOS memory at a real-mode segment. */
#define HW_DOS_MEMORY(segment) ((void *)((segment) << 4))
#define HW_IDLE()
#define HW_PACE(microseconds, polls)
/* A float that the original computes with before it is rounded: Watcom keeps the value of an assignment in an x87
 * register, which holds a double (docs/contracts.md). HW_STORED stands where the original reads the float from memory. */
typedef float HwFloat;
#define HW_STORED(variable)
/* An int with more than 24 bits does not fit a float. Where the original uses the int unrounded beside a float it is
 * HW_EXACT(integer), and HW_ADD_EXACT where it adds a float to it. Where it rounds the int before it adds a float or takes
 * one away, HW_ADD_FLOAT and HW_SUBTRACT_FLOAT stand. Other compilers do either of the two. */
#define HW_EXACT(integer) (integer)
#define HW_ADD_EXACT(integer, value) ((integer) += (value))
#define HW_ADD_FLOAT(integer, value) ((integer) += (value))
#define HW_SUBTRACT_FLOAT(integer, value) ((integer) -= (value))
/* A value that an earlier function leaves in a register or on the stack, and that a later one reads as a variable it never
 * set: HW_LEAVE stands where the value is left, HW_LEFT where the reader starts. The Watcom code has it in place. */
#define HW_LEAVE(left, value)
#define HW_LEFT(variable, left)
#define HW_LEAVE_TEXT(left, text)
#define HW_LEFT_TEXT(text, left)
/* Stands where a function writes into a text that its callers give as a constant. The Watcom code has it in place. */
#define HW_WRITE_TEXT(text)
/* A call with one argument fewer than the function reads: the last one is what the register still holds. */
#define HW_SHORT_CALL(function, a, b, left) function(a, b)
/* Stands behind the read of sound.cfg, whose bytes name the sound card of the computer. */
#define HW_SOUND_CARD(setting)

/* int386x with segment registers, and handlers that the game installs. */
#define HW_SEGREAD(sregs) segread(sregs)
#define HW_INTX(number, in, out, sregs) int386x(number, in, out, sregs)
#define HW_HANDLER_OFFSET(handler) FP_OFF(handler)
#define HW_HANDLER_SEGMENT(handler) FP_SEG(handler)
#define HW_INTERRUPT __interrupt __far
/* The mouse driver calls its handler with a far call and its own DS. */
#define HW_MOUSE_CALLBACK __far __loadds
typedef void (__interrupt __far *HwVector)(void);
#define HW_GET_VECTOR(number) _dos_getvect(number)
#define HW_SET_VECTOR(number, handler) _dos_setvect(number, handler)

#else

/* Register unions of Watcom's <i86.h> for 386 code, with the same layout and field names, so that
 * register code reads the same on both sides. The pad fields are the 2-byte fillers that Watcom
 * puts after each 16-bit register.
 */
struct DWORDREGS {
    unsigned int eax;
    unsigned int ebx;
    unsigned int ecx;
    unsigned int edx;
    unsigned int esi;
    unsigned int edi;
    unsigned int cflag;
};

/* A 16-bit register is the low half of its 32-bit register, and AL the low byte of AX, on every byte order. */
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define HW_WORD_REGISTER(name, pad) unsigned short pad, name
#define HW_BYTE_REGISTER(low, high, pad) unsigned short pad; unsigned char high, low
#else
#define HW_WORD_REGISTER(name, pad) unsigned short name, pad
#define HW_BYTE_REGISTER(low, high, pad) unsigned char low, high; unsigned short pad
#endif

struct WORDREGS {
    HW_WORD_REGISTER(ax, pad1);
    HW_WORD_REGISTER(bx, pad2);
    HW_WORD_REGISTER(cx, pad3);
    HW_WORD_REGISTER(dx, pad4);
    HW_WORD_REGISTER(si, pad5);
    HW_WORD_REGISTER(di, pad6);
    unsigned int cflag;
};

struct BYTEREGS {
    HW_BYTE_REGISTER(al, ah, pad1);
    HW_BYTE_REGISTER(bl, bh, pad2);
    HW_BYTE_REGISTER(cl, ch, pad3);
    HW_BYTE_REGISTER(dl, dh, pad4);
};

union REGS {
    struct DWORDREGS x;
    struct WORDREGS w;
    struct BYTEREGS h;
};

struct SREGS {
    unsigned short es, cs, ss, ds, fs, gs;
};

typedef void (*HwVector)(void);

/* Gives a handler a number that stands for it in a register, and the handler for that number. */
unsigned int HwRegisterHandler(void (*handler)(void));
/* Calls a software interrupt that also takes segment registers. */
int HwInterruptSegments(int number, union REGS *in, union REGS *out, struct SREGS *sregs);
/* The handler of an interrupt, such as the timer 0x1C and the keyboard 9. */
HwVector HwGetVector(int number);
void HwSetVector(int number, HwVector handler);

/* Reads one byte from an I/O port. */
int HwIn(int port);
/* Writes one byte to an I/O port. */
void HwOut(int port, int value);
/* Calls software interrupt number with the registers in and returns the registers in out. */
int HwInterrupt(int number, union REGS *in, union REGS *out);
/* Gives up the processor for a short time; called in every loop that waits for the mouse or keys. */
void HwIdle(void);
/* Gives a buffer a number that stands for its address in a register, and keeps the buffer for that number. */
unsigned int HwRegisterAddress(const void *pointer);
/* The colour text memory that the game clears at exit. */
extern unsigned char g_textMemory[4000];
/* The VGA memory: 320 by 200 bytes of palette indices, one byte per pixel. */
extern unsigned char g_vgaMemory[64000];
/* The addresses below HW_LOW_LIMIT are the DOS memory of the original's first 64 KB. A NULL pointer plus an offset reaches
 * them, and the game reads and writes them without a check. Outside Watcom HW_NEAR gives the byte of g_lowMemory that
 * the address stands for: zero at first, except in the headless game, which puts there what the emulator has. */
#define HW_LOW_LIMIT 0x10000u
extern unsigned char g_lowMemory[HW_LOW_LIMIT];
char *HwLowPointer(char *pointer);
#define HW_NEAR(pointer) ((__typeof__(pointer))HwLowPointer((char *)(pointer)))
/* The cell of the sea map at (x, y), or what the original has in memory for a cell outside the map (port/sea_map.c). */
unsigned char *HwSeaCell(unsigned char **rows, int x, int y);
#define HW_SEA_CELL(x, y) (*HwSeaCell(g_seaMapRows, x, y))

#define HW_IN(port) HwIn(port)
#define HW_OUT(port, value) HwOut(port, value)
#define HW_INT(number, in, out) HwInterrupt(number, in, out)
#define VGA_MEMORY g_vgaMemory
#define TEXT_MEMORY ((char *)g_textMemory)
#define HW_LINEAR(pointer) HwRegisterAddress(pointer)
/* DOS memory of int 31h function 100h: the block of a real-mode segment. */
void *HwDosMemory(unsigned int segment);
#define HW_DOS_MEMORY(segment) HwDosMemory(segment)
#define HW_IDLE() HwIdle()
/* The time one pass of a loop takes on the original's computer, without its delay() calls, for a loop that ran as fast as
 * the computer allowed (docs/timing.md), and how many keyboard polls the pass makes. */
void HwPace(unsigned int microseconds, int polls);
#define HW_PACE(microseconds, polls) HwPace(microseconds, polls)
typedef double HwFloat;
#define HW_STORED(variable) ((variable) = (float)(variable))
#define HW_EXACT(integer) ((double)(integer))
#define HW_ADD_EXACT(integer, value) ((integer) = (double)(integer) + (value))
#define HW_ADD_FLOAT(integer, value) ((integer) = (float)(integer) + (value))
#define HW_SUBTRACT_FLOAT(integer, value) ((integer) = (float)(integer) - (value))
extern int g_leftSailTicks;
extern int g_leftCrewTotal;
extern int g_leftDateText;
extern int g_leftChartText;
extern int g_leftShipText;
#define HW_LEAVE(left, value) ((left) = (value))
#define HW_LEFT(variable, left) ((variable) = (left))
/* The same for the first four characters of a text: the value holds them in the original's byte order. */
int HwTextValue(const char *text);
void HwSetTextValue(char *text, int value);
#define HW_LEAVE_TEXT(left, text) ((left) = HwTextValue(text))
#define HW_LEFT_TEXT(text, left) HwSetTextValue(text, left)
/* The copy of a constant that the game writes into: a constant may be in memory that nobody can write. It keeps what the
 * game wrote, as the constant does in DOS, so every call with the same constant gets the same copy. */
char *HwWritableText(const char *text);
#define HW_WRITE_TEXT(text) ((text) = HwWritableText(text))
#define HW_SHORT_CALL(function, a, b, left) function(a, b, left)
/* The portable build has one sound card, a Sound Blaster Pro 2: a setting for any card becomes the setting for this one. */
void HwSoundCard(unsigned char *setting);
#define HW_SOUND_CARD(setting) HwSoundCard(setting)
#define HW_SEGREAD(sregs) ((void)(sregs))
#define HW_INTX(number, in, out, sregs) HwInterruptSegments(number, in, out, sregs)
#define HW_HANDLER_OFFSET(handler) HwRegisterHandler((void (*)(void))(handler))
#define HW_HANDLER_SEGMENT(handler) 0
#define HW_INTERRUPT
#define HW_MOUSE_CALLBACK
#define HW_GET_VECTOR(number) HwGetVector(number)
#define HW_SET_VECTOR(number, handler) HwSetVector(number, handler)

#endif

#endif

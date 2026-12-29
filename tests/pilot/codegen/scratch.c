/* The scratch register of a memory operation goes round (docs/codegen.md, "Scratch registers").
   Each function ends with a zero store, which shows how far the ring EDX, EBX, ECX, ESI, EDI, EBP, EAX has moved, or
   for a char the ring AH, DL, DH, BL, BH, CL, CH, AL.
   Watcom 9.5b, -5r -zp1 -j. */
typedef struct {
    int a, b;
} Pair;
extern int g_x, g_y, g_z, g_list[];
extern char g_c, g_d;
extern short g_s;
extern float g_f;
void A(void);
void B(void);

/* CODE: xor edx, edx | mov dword ptr [g_z], edx */
void NothingBefore(void)
{
    A();
    g_z = 0;
}

/* An operation on an int in memory moves it, although the operation itself needs no register in the end, */
/* CODE: inc dword ptr [g_x] | call A | xor ebx, ebx | mov dword ptr [g_z], ebx */
void AfterIncrement(void)
{
    g_x++;
    A();
    g_z = 0;
}

/* CODE: inc dword ptr [g_x] | inc dword ptr [g_y] | call A | xor ecx, ecx | mov dword ptr [g_z], ecx */
void AfterTwo(void)
{
    g_x++;
    g_y++;
    A();
    g_z = 0;
}

/* a comparison with memory, */
/* CODE: cmp dword ptr [g_x], 5 | jne | call A | call A | xor ebx, ebx */
void AfterCompare(void)
{
    if (g_x == 5)
        A();
    A();
    g_z = 0;
}

/* and a constant for a global or an array element. */
/* CODE: mov dword ptr [g_y], 7 | call A | xor ebx, ebx */
void AfterConstant(void)
{
    g_y = 7;
    A();
    g_z = 0;
}

/* CODE: mov dword ptr [g_f], 0x3f800000 | call A | xor ebx, ebx */
void AfterFloat(void)
{
    g_f = 1.0;
    A();
    g_z = 0;
}

/* CODE: mov dword ptr [eax*4 + g_list], 7 | call A | xor ebx, ebx */
void AfterElement(int i)
{
    g_list[i] = 7;
    A();
    g_z = 0;
}

/* A constant through a pointer does not move it. */
/* CODE: mov dword ptr [eax], 7 | call A | xor edx, edx */
void AfterField(Pair *p)
{
    p->a = 7;
    A();
    g_z = 0;
}

/* Bytes and words have rings of their own. */
/* CODE: inc byte ptr [g_c] | call A | xor edx, edx */
void AfterByte(void)
{
    g_c++;
    A();
    g_z = 0;
}

/* A load, a copy, and a zero for a register do not count. */
/* CODE: mov eax, dword ptr [g_y] | mov dword ptr [g_x], eax | call A | xor edx, edx */
void AfterCopy(void)
{
    g_x = g_y;
    A();
    g_z = 0;
}

/* Two equal statements in two arms count twice, although their code is one in the end. */
/* CODE: inc dword ptr [g_x] | call A | xor ecx, ecx */
void AfterTwin(int i)
{
    if (i) {
        A();
        g_x++;
    } else {
        B();
        g_x++;
    }
    A();
    g_z = 0;
}

/* CODE: inc dword ptr [g_x] | call A | xor ebx, ebx */
void AfterOne(int i)
{
    if (i)
        A();
    else
        B();
    g_x++;
    A();
    g_z = 0;
}

/* The bytes have a ring of their own. */
/* CODE: call A | xor ah, ah | mov byte ptr [g_c], ah */
void ByteNothing(int i)
{
    A();
    g_c = 0;
}

/* A comparison of a char in memory moves it one step, */
/* CODE: call A | xor dl, dl | mov byte ptr [g_c], dl */
void ByteCompare(int i)
{
    if (g_d == 3)
        A();
    A();
    g_c = 0;
}


/* CODE: call A | xor bl, bl | mov byte ptr [g_c], bl */
void ByteCompares(int i)
{
    if (g_d == 3)
        A();
    if (g_d == 4)
        A();
    if (g_d == 5)
        A();
    A();
    g_c = 0;
}

/* and so does ++, */
/* CODE: inc byte ptr [g_d] | call A | xor dl, dl | mov byte ptr [g_c], dl */
void ByteIncrement(int i)
{
    g_d++;
    A();
    g_c = 0;
}

/* a constant, */
/* CODE: mov byte ptr [g_d], 1 | call A | xor dl, dl | mov byte ptr [g_c], dl */
void ByteConstant(int i)
{
    g_d = 1;
    A();
    g_c = 0;
}

/* and each of two equal statements that become one piece of code: here one comparison counts twice. */
/* CODE: call A | xor dh, dh | mov byte ptr [g_c], dh */
void ByteMerged(int i)
{
    if (i) {
        A();
        if (g_d == 3)
            A();
    } else {
        if (g_d == 3)
            A();
    }
    A();
    g_c = 0;
}

/* A char that becomes an int, a short, and an int do not move it. */
/* CODE: call A | xor ah, ah | mov byte ptr [g_c], ah */
void ByteWidened(int i)
{
    g_x = g_d;
    if (g_s == 3)
        A();
    if (g_y == 3)
        A();
    A();
    g_c = 0;
}

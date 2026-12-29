/* Which register or stack slot a value gets (docs/codegen.md, "Registers" and "Slots"). Watcom 9.5b, -5r -zp1 -j. */
int F(int);
void A(void);
extern int g_x, g_y;
void H(int, int);
void Use(int *);
void UseText(char *);

/* A value that lives over a call cannot stay in EAX. */
/* CODE: mov ebx, eax | mov eax, edx | call F | mov eax, ebx */
int KeepParameter(int a, int b)
{
    F(b);
    return a;
}

/* A copy disappears while neither name changes. */
/* SAME: KeepParameter */
int CopyParameter(int a, int b)
{
    int c;

    c = a;
    F(b);
    return c;
}

/* The order of the declarations does not decide between two values with different lives. */
/* SAME: DeclaredLast */
int DeclaredFirst(void)
{
    int a, b;

    a = F(1);
    b = F(2);
    H(a, b);
    H(a, b);
    return 0;
}

int DeclaredLast(void)
{
    int b, a;

    a = F(1);
    b = F(2);
    H(a, b);
    H(a, b);
    return 0;
}

/* A stack parameter that is used twice is loaded once. */
/* CODE: mov edx, dword ptr [esp + 4] | cmp eax, edx | jle | mov eax, edx | add eax, edx */
int StackParameter(int a, int b, int c, int d, int e)
{
    if (a > e)
        a = e;
    return a + e;
}

/* CODE: add eax, dword ptr [esp + 4] | ret 4 */
int StackParameterOnce(int a, int b, int c, int d, int e)
{
    return a + e;
}

/* Slots: the first declaration lies highest, */
/* CODE: lea eax, [esp + 8] | call Use | lea eax, [esp + 4] | call Use | mov eax, esp | call Use */
int SlotsInOrder(void)
{
    int a, b, c;

    Use(&a);
    Use(&b);
    Use(&c);
    return 0;
}

/* and what is larger lies lower. */
/* CODE: lea eax, [esp + 0x2c] | call Use | mov eax, esp | call UseText | lea eax, [esp + 0x28] */
int SlotsBySize(void)
{
    int a;
    char text[40];
    int b;

    Use(&a);
    UseText(text);
    Use(&b);
    return 0;
}

/* A local that nothing uses takes no slot. */
/* SAME: SlotsInOrder */
int SlotsUnused(void)
{
    int a, b, c, unused;

    Use(&a);
    Use(&b);
    Use(&c);
    return 0;
}

/* A parameter that must lie in memory is pushed when its store is the first instruction. */
/* CODE: push eax | mov eax, esp | call Use | mov eax, edx | add esp, 4 */
int PushedParameter(int a, int b)
{
    Use(&a);
    return b;
}

/* The value with the most uses is served first, and a use inside a loop counts ten times. The registers are handed
   out in the order EAX, EDX, EBX, ECX, ESI, EDI, EBP: here EAX and EDX are the arguments of H. */
/* CODE: mov esi, eax | mov eax, 1 | call F | mov ecx, eax | xor ebx, ebx */
int ServedByUse(int n)
{
    int once, i;

    once = F(1);
    for (i = 0; i < n; i++)
        H(once, i);
    return once;
}

/* One variable for two jobs is one value when it lives over a branch. Its uses add up, so it is served before b. */
/* CODE: mov ebx, edx | call F | mov edx, eax | cmp ebx, 1 */
void OneForTwo(int a, int b)
{
    int n;

    n = F(a);
    if (b == 1)
        A();
    g_x = (n + b) ^ b;
    n = F(3);
    if (g_y == 1)
        A();
    g_y = n;
}

/* Two variables are two values with fewer uses each: now b comes first and keeps EDX. */
/* CODE: call F | mov ebx, eax | cmp edx, 1 | jne | call A | add ebx, edx | xor ebx, edx | mov dword ptr [g_x], ebx | mov eax, 3 | call F | mov edx, eax */
void TwoForTwo(int a, int b)
{
    int n;
    int m;

    n = F(a);
    if (b == 1)
        A();
    g_x = (n + b) ^ b;
    m = F(3);
    if (g_y == 1)
        A();
    g_y = m;
}

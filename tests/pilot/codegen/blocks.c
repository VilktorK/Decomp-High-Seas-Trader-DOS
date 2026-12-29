/* The order of the blocks and the shape of loops (docs/codegen.md, "Blocks"). Watcom 9.5b, -5r -zp1 -j. */
extern int g_x, g_y;
extern char g_text[];
void A(void);
void B(void);
void Fill(char *text);

/* for: a jump to the test, which stands at the bottom */
/* CODE: xor edx, edx | jmp | call A | inc edx | cmp edx, ebx | jl */
void LoopFor(int n)
{
    int i;

    for (i = 0; i < n; i++)
        A();
}

/* while: the test at the top, and a jump back */
/* CODE: xor edx, edx | cmp edx, ebx | jge | call A | inc edx | jmp */
void LoopWhile(int n)
{
    int i;

    i = 0;
    while (i < n) {
        A();
        i++;
    }
}

/* SAME: LoopWhile */
void LoopBreak(int n)
{
    int i;

    i = 0;
    for (;;) {
        if (i >= n)
            break;
        A();
        i++;
    }
}

/* do: the test at the bottom, without a jump to it */
/* CODE: xor edx, edx | call A | inc edx | cmp edx, ebx | jl */
void LoopDo(int n)
{
    int i;

    i = 0;
    do {
        A();
        i++;
    } while (i < n);
}

/* The arm that comes first in the source comes first in the code. */
/* CODE: test eax, eax | je | call A */
void ThenElse(int x)
{
    if (x)
        A();
    else
        B();
    g_x = 1;
}

/* CODE: test eax, eax | jne | call B */
void ElseThen(int x)
{
    if (!x)
        B();
    else
        A();
    g_x = 1;
}

/* DIFFERS: ExitLast */
/* CODE: cmp eax, 5 | jle | mov dword ptr [g_x], 3 */
int ExitFirst(int x)
{
    if (x > 5) {
        g_x = 3;
        return 1;
    }
    g_y = 2;
    return 0;
}

/* CODE: cmp eax, 5 | jg | mov dword ptr [g_y], 2 */
int ExitLast(int x)
{
    if (x <= 5) {
        g_y = 2;
        return 0;
    }
    g_x = 3;
    return 1;
}

/* Two constants that differ by one, and nothing else: no branch. */
/* CODE: cmp eax, 5 | setg al | and eax, 0xff | ret */
int GreaterFirst(int x)
{
    if (x > 5)
        return 1;
    return 0;
}

/* SAME: GreaterFirst */
int GreaterLast(int x)
{
    if (x <= 5)
        return 0;
    return 1;
}

/* Equal ends of two arms are one piece of code, so writing the end once or twice is the same. */
/* SAME: SameTailOnce */
void SameTailTwice(int x)
{
    if (x) {
        A();
        g_x = 1;
    } else {
        B();
        g_x = 1;
    }
}

void SameTailOnce(int x)
{
    if (x)
        A();
    else
        B();
    g_x = 1;
}

/* SAME: Nested */
void Both(int a, int b)
{
    if (a && b)
        A();
}

void Nested(int a, int b)
{
    if (a)
        if (b)
            A();
}

/* two exits: the second one knows that a register holds 2 already */
/* CODE: mov ecx, 2 | add edx, dword ptr [g_y] | test edx, edx | jge | mov eax, ecx | jmp */
int TwoExits(int a, int b)
{
    int kind;
    char text[8];

    kind = 0;
    Fill(text);
    if (a < 0) {
        kind = 1;
        a += g_x;
        if (a < 0)
            return 2;
    }
    if (b < 0) {
        kind = 2;
        b += g_y;
        if (b < 0)
            return 2;
    }
    g_x = a + text[0];
    g_y = b;
    return kind + 1;
}

/* a shared exit: a block with two entries knows nothing, so the 2 is loaded */
/* CODE: mov ecx, 2 | add edx, dword ptr [g_y] | test edx, edx | jl | mov eax, dword ptr [esp - 3] */
int SharedExit(int a, int b)
{
    int kind;
    char text[8];

    kind = 0;
    Fill(text);
    if (a < 0) {
        kind = 1;
        a += g_x;
        if (a < 0) {
outside:
            return 2;
        }
    }
    if (b < 0) {
        kind = 2;
        b += g_y;
        if (b < 0)
            goto outside;
    }
    g_x = a + text[0];
    g_y = b;
    return kind + 1;
}

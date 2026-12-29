/* The order in which operands are computed (docs/codegen.md, "Order"). Watcom 9.5b, -5r -zp1 -j. */
extern int g_x, g_y;
extern char g_c;
int F(int);
void H(int, int);

/* The operand with more nodes comes first, so a call comes before a variable. */
/* CODE: call F | add eax, dword ptr [g_x] | ret */
int CallLast(void)
{
    return g_x + F(3);
}

/* SAME: CallLast */
int CallFirst(void)
{
    return F(3) + g_x;
}

/* CODE: add eax, edx | add eax, ebx | ret */
int SumLeft(int a, int b, int c)
{
    return a + b + c;
}

/* CODE: add edx, ebx | add eax, edx | ret */
int SumRight(int a, int b, int c)
{
    return a + (b + c);
}

/* A row offset in its own parentheses is computed first and added last. */
/* CODE: mov ecx, ebx | shl ecx, 8 | shl ebx, 6 | add ebx, ecx | add eax, edx | add eax, ebx */
int RowOffset(int a, int x, int y)
{
    return a + x + ((y << 8) + (y << 6));
}

/* CODE: add edx, eax | mov eax, ebx | shl eax, 8 | add edx, eax | mov eax, ebx | shl eax, 6 | add eax, edx */
int RowOffsetFlat(int a, int x, int y)
{
    return a + x + (y << 8) + (y << 6);
}

/* CODE: add ebx, ecx | add eax, ebx | add eax, edx */
int RowOffsetFirst(int a, int x, int y)
{
    return a + ((y << 8) + (y << 6)) + x;
}

/* Arguments: the last one first. */
/* CODE: mov eax, 2 | call F | mov edx, eax | mov eax, 1 | call F | call H */
void Arguments(void)
{
    H(F(1), F(2));
}

/* The left side of a comparison is the one that is loaded. */
/* CODE: mov eax, dword ptr [g_x] | cmp eax, dword ptr [g_y] */
int CompareLeft(void)
{
    return g_x < g_y;
}

/* CODE: mov eax, dword ptr [g_y] | cmp eax, dword ptr [g_x] */
int CompareRight(void)
{
    return g_y > g_x;
}

/* A char against a constant from 0 to 127 stays a byte. */
/* CODE: cmp byte ptr [g_c], 5 */
int ByteCompare(void)
{
    return g_c == 5;
}

/* CODE: mov eax, dword ptr [g_c+0xfffffffd] | sar eax, 0x18 | cmp eax, -1 */
int NegativeCompare(void)
{
    return g_c == -1;
}

/* CODE: test byte ptr [g_c], 3 */
int ByteTest(void)
{
    return (g_c & 3) != 0;
}

/* CODE: mov eax, dword ptr [g_c+0xfffffffd] | sar eax, 0x18 | test al, 3 */
int IntTest(void)
{
    return ((int)g_c & 3) != 0;
}

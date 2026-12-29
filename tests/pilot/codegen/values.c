/* Which values are kept, reloaded, or joined (docs/codegen.md, "Values"). Watcom 9.5b, -5r -zp1 -j. */
typedef struct {
    int a, b, width, height, e, f, g, count, p;
} Record;
extern float g_f;
extern Record *g_plain;
extern Record * volatile g_shared;
extern int g_width, g_height, g_x, g_y;
extern char g_c, g_d;
extern short g_s;
extern volatile char g_v;
void F(void);
char *Get(int);

/* The address of g_plain[id] is computed once. */
/* CODE: shl edx, 2 | mov eax, dword ptr [g_plain] | add eax, edx | mov edx, dword ptr [eax + 8] */
void PlainPointer(int id)
{
    g_width = g_plain[id].width;
    g_height = g_plain[id].height;
}

/* A volatile pointer is loaded for each use, and then the scale moves into the address. */
/* CODE: add eax, edx | mov edx, dword ptr [g_shared] | mov edx, dword ptr [edx + eax*4 + 8] */
/* CODE: mov edx, dword ptr [g_shared] | mov eax, dword ptr [edx + eax*4 + 0xc] */
void SharedPointer(int id)
{
    g_width = g_shared[id].width;
    g_height = g_shared[id].height;
}

/* A cast to volatile does nothing: the declaration decides. */
/* SAME: PlainPointer */
void CastPointer(int id)
{
    g_width = (*(Record * volatile *)&g_plain)[id].width;
    g_height = (*(Record * volatile *)&g_plain)[id].height;
}

/* CODE: inc dword ptr [g_x] | ret */
void StepIncrement(void)
{
    g_x++;
}

/* SAME: StepIncrement */
void StepAdd(void)
{
    g_x += 1;
}

/* SAME: StepIncrement */
void StepAssign(void)
{
    g_x = g_x + 1;
}

/* CODE: mov edx, dword ptr [g_x] | inc edx | mov dword ptr [g_x], edx | cmp edx, 9 */
void StepInCondition(void)
{
    if (++g_x > 9)
        g_x = 0;
}

/* SAME: StepInCondition */
void StepBeforeCondition(void)
{
    g_x++;
    if (g_x > 9)
        g_x = 0;
}

/* CODE: xor edx, edx | mov dword ptr [g_x], edx | mov dword ptr [g_y], edx */
void ZeroInts(void)
{
    g_x = 0;
    g_y = 0;
}

/* The scratch register of a byte is AH first, and DL for the next one after a call. */
/* CODE: xor ah, ah | mov byte ptr [g_c], ah | call F | xor dl, dl | mov byte ptr [g_d], dl */
void ZeroChars(void)
{
    g_c = 0;
    F();
    g_d = 0;
}

/* CODE: mov eax, dword ptr [g_c+0xfffffffd] | sar eax, 0x18 */
int WidenChar(void)
{
    return g_c;
}

/* CODE: mov eax, dword ptr [g_s+0xfffffffe] | sar eax, 0x10 */
int WidenShort(void)
{
    return g_s;
}

/* CODE: movsx eax, byte ptr [g_v] */
int WidenVolatile(void)
{
    return g_v;
}

/* Which side of an assignment is read again decides how long its pointer lives, and so the register of the value. */
/* CODE: mov bl, byte ptr [edx] | mov byte ptr [eax], bl | movsx eax, bl */
int ReadSource(char *to, char *from)
{
    *to = *from;
    return *from;
}

/* CODE: mov dl, byte ptr [edx] | mov byte ptr [eax], dl | movsx eax, dl */
int ReadTarget(char *to, char *from)
{
    *to = *from;
    return *to;
}

/* SAME: ReadTarget */
int ReadLocal(char *to, char *from)
{
    char value;

    value = *from;
    *to = value;
    return value;
}

/* A float that counts up: the constant is an int or a float, and the variable is added from memory. */
/* CODE: fld1 | fadd dword ptr [g_f] | fstp dword ptr [g_f] */
void FloatStep(void)
{
    g_f++;
}

/* SAME: FloatStep */
void FloatPlusOne(void)
{
    g_f = 1 + g_f;
}

/* With a double constant the variable is loaded first. */
/* CODE: fld dword ptr [g_f] | fld1 | faddp st(1) | fstp dword ptr [g_f] */
void FloatPlusDouble(void)
{
    g_f = 1.0 + g_f;
}

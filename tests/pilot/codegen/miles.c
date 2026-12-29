/* AREA: miles */
/* Watcom 10.0, -4r -s -zp4: what holds for the Miles library (docs/codegen.md, "Miles"). */
typedef struct {
    int a, b, c;
} Record;
extern int g_x, g_y;
void F(int);

/* CODE: inc dword ptr [eax + 4] | ret */
void FieldIncrement(Record *r)
{
    r->b++;
}

/* SAME: FieldIncrement */
void FieldAssign(Record *r)
{
    r->b = r->b + 1;
}

/* CODE: jmp | mov eax, edx | call F | inc edx | cmp edx, ebx | jl */
void LoopFor(int n)
{
    int i;

    for (i = 0; i < n; i++)
        F(i);
}

/* CODE: cmp edx, ebx | jge | mov eax, edx | call F | inc edx | jmp */
void LoopWhile(int n)
{
    int i;

    i = 0;
    while (i < n) {
        F(i);
        i++;
    }
}

/* char is unsigned here, because the library was compiled without -j. */
/* CODE: mov al, byte ptr [eax] | and eax, 0xff */
int WidenChar(char *p)
{
    return *p;
}

/* What a call shows about its declaration (docs/codegen.md, "Calls"). Watcom 9.5b, -5r -zp1 -j.
 * The caller converts a narrow argument or result only when it sees the type. */
extern char g_c;
extern int g_x;
int Undeclared();
int CharParameter(char value);
char CharResult();
void Later();

/* A char in memory that becomes an int is read together with the three bytes in front of it. */
/* CODE: mov eax, dword ptr [g_c+0xfffffffd] | sar eax, 0x18 | call Undeclared */
void PassChar(void)
{
    Undeclared(g_c);
    g_x = 1;
}

/* A char variable for a char parameter needs no conversion, so the code is the same with the prototype. */
/* CODE: mov eax, dword ptr [g_c+0xfffffffd] | sar eax, 0x18 | call CharParameter */
void PassCharToChar(void)
{
    CharParameter(g_c);
    g_x = 1;
}

/* An int for a char parameter is narrowed when the caller sees the parameter. */
/* CODE: inc al | cbw | cwde | call CharParameter */
void PassIntToChar(int value)
{
    CharParameter(value + 1);
    g_x = 1;
}

/* It is passed whole when the caller does not: a function of another file... */
/* CODE: inc eax | call Undeclared */
void PassIntToOtherFile(int value)
{
    Undeclared(value + 1);
    g_x = 1;
}

/* ...or one that this file defines further down. */
/* CODE: inc eax | call Later */
void PassIntToLater(int value)
{
    Later(value + 1);
    g_x = 1;
}

void Later(char value)
{
    g_c = value;
}

/* Behind the definition its parameter types hold, whatever the declaration above said. */
/* CODE: inc al | cbw | cwde | call Later */
void PassIntToEarlier(int value)
{
    Later(value + 1);
    g_x = 1;
}

/* A function that the file never declares has the result type int, so all of EAX is compared. */
/* CODE: call NeverDeclared | cmp eax, 1 */
void TestInt(int value)
{
    if (NeverDeclared(value) == 1)
        g_c = 5;
}

/* CODE: call CharResult | cmp al, 1 */
void TestChar(int value)
{
    if (CharResult(value) == 1)
        g_c = 5;
}

/* Such a result is compared in AL when it is first stored in a char variable. */
/* CODE: call NeverDeclared | cmp al, 1 */
void TestStoredChar(int value)
{
    char result;

    result = NeverDeclared(value);
    if (result == 1)
        g_c = 5;
}

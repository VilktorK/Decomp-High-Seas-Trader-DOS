/* Runs Watcom's WCC386.EXE (a Windows console program of 30 to 40 imports) on Linux without Wine, one fork per compile.
 *
 *   loader COMPILER.EXE ROOT VERSION   jobs come on stdin, one per line: the command line for the compiler
 *
 * The compiler writes its messages and its object file into memory. The answer to a job on stdout is a line
 * "EXIT-CODE MESSAGE-BYTES OBJECT-BYTES", then the messages, then the object file.
 *
 * Paths: P:\ is ROOT, T:\ is ROOT/toolchain (names in any case). Nothing else can be opened, and nothing can be written.
 * It is freestanding because the container has no 32-bit C library: every call is a Linux system call.
 */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
#define API __attribute__((stdcall))

int g_six;                                              /* used by the assembly below */
static int sys(int n, int a, int b, int c, int d, int e, int f)
{
    int r;
    if (n == 192) {                                     /* mmap2 takes six arguments: EBP holds the last */
        g_six = f;
        __asm__ volatile("push %%ebp; mov g_six, %%ebp; int $0x80; pop %%ebp" : "=a"(r)
                         : "a"(n), "b"(a), "c"(b), "d"(c), "S"(d), "D"(e) : "memory");
        return r;
    }
    __asm__ volatile("int $0x80" : "=a"(r) : "a"(n), "b"(a), "c"(b), "d"(c), "S"(d), "D"(e) : "memory");
    return r;
}
#define EXIT(c) sys(252, c, 0, 0, 0, 0, 0)
#define READ(f, p, n) sys(3, f, (int)(p), n, 0, 0, 0)
#define WRITE(f, p, n) sys(4, f, (int)(p), n, 0, 0, 0)
#define OPEN(p) sys(5, (int)(p), 0, 0, 0, 0, 0)
#define CLOSE(f) sys(6, f, 0, 0, 0, 0, 0)

static u32 len(const char *s) { u32 n = 0; while (s[n]) n++; return n; }
void *memcpy(void *d, const void *s, u32 n) { u8 *a = d; const u8 *b = s; while (n--) *a++ = *b++; return d; }
void *memset(void *d, int c, u32 n) { u8 *a = d; while (n--) *a++ = c; return d; }
static int same(const char *a, const char *b) { while (*a && *a == *b) a++, b++; return *a == *b; }
static void say(const char *s) { WRITE(2, s, len(s)); }
static void hex(u32 v) { char b[12]; int i; for (i = 0; i < 8; i++) b[i] = "0123456789abcdef"[v >> (28 - 4 * i) & 15]; b[8] = '\n'; WRITE(2, b, 9); }
static void die(const char *s) { say("loader: "); say(s); say("\n"); EXIT(99); }
static void *map(u32 at, u32 size, int shared)
{
    int r = sys(192, at, size, 7, (shared ? 1 : 2) | 0x20 | (at ? 0x10 : 0), -1, 0);
    if (r < 0 && r > -4096) die("mmap");
    return (void *)r;
}

/* The compiler keeps flags in the top bit of an address, or compares addresses with a sign: all it gets lies below 2 GB,
 * as under Windows. */
#define STACK_AT 0x04000000
#define HEAP_AT 0x10000000
#define HEAP_SIZE 0x10000000
#define ANSWER_AT 0x30000000
#define WORK_AT 0x38000000

/* -- files -- */
#define SLOTS 64
#define OUTPUT_MAX 0x400000
struct Shared { int messages, object; u8 message[0x40000]; u8 data[OUTPUT_MAX]; };
static struct Shared *g_out;
static struct { int kind; int fd; u32 at; } g_files[SLOTS];     /* 0 free, 1 file to read, 2 in memory, 3 search */
static struct { u8 *data; int size; } g_memory[4];              /* 0 is the object file, the others are work files */
static u32 g_lastError;
static char *g_root, *g_command;
static char g_exe[260];

static char low(char c) { return c >= 'A' && c <= 'Z' ? c + 32 : c; }
/* The entry of a folder with this name in any case. */
static int same_name(const char *folder, char *name)
{
    static char entries[32768];
    int fd = OPEN(folder), n;
    if (fd < 0) return 0;
    while ((n = sys(220, fd, (int)entries, sizeof entries, 0, 0, 0)) > 0) {     /* getdents64 */
        int at = 0;
        while (at < n) {
            char *e = entries + at + 19; u32 i = 0;
            while (e[i] && low(e[i]) == low(name[i])) i++;
            if (!e[i] && !name[i]) { memcpy(name, e, i); CLOSE(fd); return 1; }
            at += *(u16 *)(entries + at + 16);
        }
    }
    CLOSE(fd);
    return 0;
}
static int linux_path(const char *name, char *out)
{
    u32 n = len(g_root), start;
    memcpy(out, g_root, n);
    if (name[0] && name[1] == ':') {
        if (low(name[0]) == 't') { memcpy(out + n, "/toolchain", 10); n += 10; }
        else if (low(name[0]) != 'p') return 0;
        name += 2;
    } else return 0;                                    /* no current folder: every path is a full one */
    start = n;
    while (*name) { out[n++] = *name == '\\' ? '/' : *name; name++; }
    out[n] = 0;
    { int fd = OPEN(out); if (fd >= 0) { CLOSE(fd); return 1; } }
    /* Try each step in any case. */
    while (out[start] == '/') {
        u32 e = start + 1; char keep;
        while (out[e] && out[e] != '/') e++;
        keep = out[e]; out[e] = 0;
        { int fd = OPEN(out);
          if (fd >= 0) CLOSE(fd);
          else { out[start] = 0; if (!same_name(start ? out : "/", out + start + 1)) return 0; out[start] = '/'; } }
        out[e] = keep; start = e;
    }
    return 1;
}
static int slot(int kind, int fd)
{
    int i;
    for (i = 4; i < SLOTS; i++) if (!g_files[i].kind) { g_files[i].kind = kind; g_files[i].fd = fd; g_files[i].at = 0; return i; }
    die("too many files"); return 0;
}
static int API CreateFileA(const char *name, u32 access, u32 share, void *sa, u32 how, u32 flags, void *t)
{
    char path[600]; int fd;
    if (access & 0x40000000) {                          /* GENERIC_WRITE: the object file or a work file, in memory */
        u32 n = len(name); int i = 1;
        if (n >= 7 && same(name + n - 7, "out.obj")) i = 0;
        else while (g_memory[i].data) if (++i == 4) die("too many work files");
        if (i) g_memory[i].data = map(WORK_AT + i * OUTPUT_MAX, OUTPUT_MAX, 0);
        g_memory[i].size = 0;
        return slot(2, i);
    }
    if (!linux_path(name, path) || (fd = OPEN(path)) < 0) { g_lastError = 2; return -1; }
    return slot(1, fd);
}
static int API CloseHandle(int h)
{
    if (h >= 4 && h < SLOTS) { if (g_files[h].kind == 1) CLOSE(g_files[h].fd); g_files[h].kind = 0; }
    return 1;
}
static int API ReadFile(int h, void *p, u32 n, u32 *done, void *o)
{
    int r = 0;
    if (h >= 4 && h < SLOTS && g_files[h].kind == 1) r = READ(g_files[h].fd, p, n);
    if (h >= 4 && h < SLOTS && g_files[h].kind == 2) {
        r = g_memory[g_files[h].fd].size - g_files[h].at;
        if (r > (int)n) r = n;
        if (r < 0) r = 0;
        memcpy(p, g_memory[g_files[h].fd].data + g_files[h].at, r); g_files[h].at += r;
    }
    if (r < 0) { *done = 0; g_lastError = 5; return 0; }
    *done = r; return 1;
}
static int API WriteFile(int h, const void *p, u32 n, u32 *done, void *o)
{
    *done = n;
    if (h >= 4 && h < SLOTS && g_files[h].kind == 2) {
        int i = g_files[h].fd;
        if (g_files[h].at + n > OUTPUT_MAX) die("a written file is too big");
        memcpy(g_memory[i].data + g_files[h].at, p, n); g_files[h].at += n;
        if ((int)g_files[h].at > g_memory[i].size) g_memory[i].size = g_files[h].at;
        if (!i) g_out->object = g_memory[0].size;
    } else {
        if (g_out->messages + n > sizeof g_out->message) n = sizeof g_out->message - g_out->messages;
        memcpy(g_out->message + g_out->messages, p, n); g_out->messages += n;
    }
    return 1;
}
static u32 API SetFilePointer(int h, int off, int *high, u32 how)
{
    if (h < 4 || h >= SLOTS) { g_lastError = 6; return -1; }
    if (g_files[h].kind == 1) return sys(19, g_files[h].fd, off, how, 0, 0, 0);
    g_files[h].at = how == 0 ? off : how == 1 ? g_files[h].at + off : g_memory[g_files[h].fd].size + off;
    return g_files[h].at;
}
static u32 API GetFileAttributesA(const char *name)
{
    char path[600]; int fd;
    if (!linux_path(name, path) || (fd = OPEN(path)) < 0) { g_lastError = 2; return -1; }
    CLOSE(fd); return 0x20;
}
static int API FindFirstFileA(const char *name, u8 *data)
{
    char path[600]; int fd; u32 i, n = 0;
    memset(data, 0, 320);
    if (!linux_path(name, path) || (fd = OPEN(path)) < 0) { g_lastError = 2; return -1; }
    *(u32 *)data = 0x20;
    *(u32 *)(data + 20) = 0x40000000; *(u32 *)(data + 24) = 0x01b00000;
    *(u32 *)(data + 32) = sys(19, fd, 0, 2, 0, 0, 0);
    CLOSE(fd);
    for (i = 0; name[i]; i++) if (name[i] == '\\' || name[i] == ':') n = i + 1;
    memcpy(data + 44, name + n, len(name + n) + 1);
    return slot(3, 0);
}
static int API FindClose(int h) { g_files[h].kind = 0; return 1; }
static int API DeleteFileA(const char *name) { g_lastError = 2; return 0; }
static int API GetFileType(int h) { return h >= 4 ? 1 : 2; }
static int API GetStdHandle(int n) { return n == -10 ? 1 : n == -11 ? 2 : 3; }
static int API GetConsoleMode(int h, u32 *m) { return 0; }
static int API SetConsoleMode(int h, u32 m) { return 1; }
static u32 API GetCurrentDirectoryA(u32 n, char *p) { memcpy(p, "P:\\", 4); return 3; }
static int API SetCurrentDirectoryA(const char *p) { return 1; }
static u32 API GetFullPathNameA(const char *name, u32 n, char *out, char **last)
{
    u32 i, k = 0;
    if (!(name[0] && name[1] == ':')) { memcpy(out, "P:\\", 3); k = 3; }
    memcpy(out + k, name, len(name) + 1);
    for (i = 0; out[i]; i++) if (out[i] == '/') out[i] = '\\';
    for (i = k = 0; out[i];) {                          /* take out \. and \.. */
        if (out[i] == '\\' && out[i + 1] == '.' && (out[i + 2] == '\\' || !out[i + 2])) i += 2;
        else if (out[i] == '\\' && out[i + 1] == '.' && out[i + 2] == '.' && (out[i + 3] == '\\' || !out[i + 3])) {
            i += 3;
            while (k > 2 && out[--k] != '\\') ;
        } else out[k++] = out[i++];
    }
    out[k] = 0;
    if (last) { *last = out; for (i = 0; out[i]; i++) if (out[i] == '\\') *last = out + i + 1; }
    return len(out);
}
/* -- the rest -- */
static void API ExitProcess(u32 c) { EXIT(c); }
static char *API GetCommandLineA(void) { return g_command; }
static u32 API GetCurrentProcessId(void) { return 100; }
static u32 API GetCurrentThreadId(void) { return 101; }
static char g_environment[600];
static char *API GetEnvironmentStrings(void) { return g_environment; }
static u32 API GetLastError(void) { return g_lastError; }
static u32 API GetModuleFileNameA(int h, char *p, u32 n) { memcpy(p, g_exe, len(g_exe) + 1); return len(g_exe); }
static void *API GetProcAddress(int h, const char *name) { return 0; }
static int API LoadLibraryA(const char *name) { return 0; }
static void API GetSystemTime(u16 *t) { t[0] = 1994; t[1] = 1; t[2] = 6; t[3] = 1; t[4] = t[5] = t[6] = t[7] = 0; }
static u32 API GetVersion(void) { return 0x00000a03 | 0u << 16; }
static int API FileTimeToDosDateTime(void *f, u16 *date, u16 *time) { *date = 0x1c21; *time = 0; return 1; }
/* Only the 10.0 compiler imports these. */
static void API GetLocalTime(u16 *t) { GetSystemTime(t); }
static int API FileTimeToLocalFileTime(const u32 *f, u32 *out) { out[0] = f[0]; out[1] = f[1]; return 1; }
static int API LocalFileTimeToFileTime(const u32 *f, u32 *out) { out[0] = f[0]; out[1] = f[1]; return 1; }
static int API DosDateTimeToFileTime(u32 date, u32 time, u32 *out) { out[0] = 0; out[1] = 0x01b00000; return 1; }
static int API GetFileTime(int h, u32 *made, u32 *read, u32 *written)
{
    if (made) { made[0] = 0; made[1] = 0x01b00000; }
    if (read) { read[0] = 0; read[1] = 0x01b00000; }
    if (written) { written[0] = 0; written[1] = 0x01b00000; }
    return 1;
}
static int API SetConsoleCtrlHandler(void *f, int add) { return 1; }
static int API FindNextFileA(int h, u8 *data) { g_lastError = 18; return 0; }
static int API MoveFileA(const char *a, const char *b) { die("MoveFile"); return 0; }
static int API PeekConsoleInputA(int h, void *p, u32 n, u32 *done) { *done = 0; return 0; }
static int API ReadConsoleInputA(int h, void *p, u32 n, u32 *done) { die("ReadConsoleInput"); return 0; }
static int API SetEndOfFile(int h)
{
    if (h >= 4 && h < SLOTS && g_files[h].kind == 2) { g_memory[g_files[h].fd].size = g_files[h].at; if (!g_files[h].fd) g_out->object = g_files[h].at; }
    return 1;
}
static void API RtlUnwind(void *a, void *b, void *c, void *d) { die("RtlUnwind"); }
static u8 *g_heap, *g_heapEnd;
static void *API LocalAlloc(u32 flags, u32 n)
{
    u8 *p = g_heap;
    n = (n + 15) & ~15u;
    if (g_heap + n > g_heapEnd) { g_lastError = 8; return 0; }
    g_heap += n;
    return p;
}

static const struct { const char *name; void *code; } g_exports[] = {
#define E(x) { #x, (void *)x },
    E(CloseHandle) E(CreateFileA) E(DeleteFileA) E(ExitProcess) E(FileTimeToDosDateTime) E(FindClose) E(FindFirstFileA)
    E(GetCommandLineA) E(GetConsoleMode) E(GetCurrentDirectoryA) E(GetCurrentProcessId) E(GetCurrentThreadId)
    E(GetEnvironmentStrings) E(GetFileAttributesA) E(GetFileType) E(GetFullPathNameA) E(GetLastError)
    E(GetModuleFileNameA) E(GetProcAddress) E(GetStdHandle) E(GetSystemTime) E(GetVersion) E(LoadLibraryA) E(LocalAlloc)
    E(GetLocalTime) E(FileTimeToLocalFileTime) E(LocalFileTimeToFileTime) E(DosDateTimeToFileTime) E(GetFileTime)
    E(SetConsoleCtrlHandler) E(FindNextFileA) E(MoveFileA) E(PeekConsoleInputA) E(ReadConsoleInputA) E(SetEndOfFile)
    E(ReadFile) E(RtlUnwind) E(SetConsoleMode) E(SetCurrentDirectoryA) E(SetFilePointer) E(WriteFile)
};

static u32 load(const char *path)
{
    int fd = OPEN(path), size, i, k;
    u8 *file, *pe, *base;
    u32 *imports;
    if (fd < 0) die("no compiler");
    size = sys(19, fd, 0, 2, 0, 0, 0); sys(19, fd, 0, 0, 0, 0, 0);
    file = map(0, size, 0);
    for (i = 0; i < size; i += k) if ((k = READ(fd, file + i, size - i)) <= 0) die("read");
    CLOSE(fd);
    pe = file + *(u32 *)(file + 0x3c);
    base = map(*(u32 *)(pe + 0x34), *(u32 *)(pe + 0x50), 0);
    for (i = 0; i < *(u16 *)(pe + 6); i++) {
        u32 *s = (u32 *)(pe + 24 + *(u16 *)(pe + 20) + 40 * i);
        if (s[5]) memcpy(base + s[3], file + s[5], s[4]);
    }
    for (imports = (u32 *)(base + *(u32 *)(pe + 0x80)); imports[3]; imports += 5) {
        u32 *names = (u32 *)(base + (imports[0] ? imports[0] : imports[4])), *slots = (u32 *)(base + imports[4]);
        for (; *names; names++, slots++) {
            for (i = 0; i < (int)(sizeof g_exports / sizeof *g_exports); i++)
                if (same((char *)base + *names + 2, g_exports[i].name)) break;
            if (i == sizeof g_exports / sizeof *g_exports) die("an import is missing");
            *slots = (u32)g_exports[i].code;
        }
    }
    return (u32)base + *(u32 *)(pe + 0x28);
}

static void number(int v, char end)
{
    char b[16]; int i = 15; u32 u = v < 0 ? 0u - v : (u32)v;
    b[i] = end;
    do { b[--i] = '0' + u % 10; u /= 10; } while (u);
    if (v < 0) b[--i] = '-';
    WRITE(1, b + i, 16 - i);
}
static void send(const u8 *p, int n) { int k; while (n > 0) { k = WRITE(1, p, n); if (k <= 0) EXIT(1); p += k; n -= k; } }

/* Waits for the compiler and sends its answer. */
static void answer(int child)
{
    int status;
    sys(7, child, (int)&status, 0, 0, 0, 0);
    number(status & 0x7f ? -(status & 0x7f) : status >> 8 & 0xff, ' ');
    number(g_out->messages, ' '); number(g_out->object, '\n');
    send(g_out->message, g_out->messages); send(g_out->data, g_out->object);
}

static void run(u32 entry)
{
    static u32 teb[64];
    static struct { int number; u32 base, limit, flags; } area = { -1, 0, 0xfffff, 0x51 };
    u8 *stack = map(STACK_AT, 0x400000, 0);
    u32 top = (u32)stack + 0x3ff000;
    teb[0] = 0xffffffff; teb[1] = top; teb[2] = (u32)stack; teb[6] = (u32)teb;
    area.base = (u32)teb;
    if (sys(243, (int)&area, 0, 0, 0, 0, 0)) die("set_thread_area");
    __asm__ volatile("mov %0, %%fs" : : "r"(area.number * 8 + 3));
    __asm__ volatile("mov %0, %%esp; call *%1; push %%eax; call ExitProcess" : : "r"(top), "r"(entry));
}

static void add(char **p, const char *s) { memcpy(*p, s, len(s)); *p += len(s); }

void start(u32 *stack)
{
    char **argv = (char **)(stack + 1), *p;
    static char line[4096];
    u32 entry, n = 0;
    if (stack[0] != 4) die("usage: loader COMPILER.EXE ROOT VERSION");
    g_root = argv[2];
    p = g_exe; add(&p, "T:\\"); add(&p, argv[3]); add(&p, "\\BINNT\\WCC386.EXE");
    p = g_environment;
    add(&p, "INCLUDE=T:\\"); add(&p, argv[3]); add(&p, "\\H"); p++;
    add(&p, "WATCOM=T:\\"); add(&p, argv[3]); p++;
    add(&p, "PATH=T:\\"); add(&p, argv[3]); add(&p, "\\BINNT"); p++;
    entry = load(argv[1]);
    g_out = map(ANSWER_AT, sizeof *g_out, 1);
    g_memory[0].data = g_out->data;
    g_heap = map(HEAP_AT, HEAP_SIZE, 0); g_heapEnd = g_heap + HEAP_SIZE;
    g_command = line;
    for (;;) {
        int k = READ(0, line + n, 1), child;
        if (k <= 0) EXIT(0);
        if (line[n] != '\n') { if (++n >= sizeof line) die("line too long"); continue; }
        line[n] = 0; n = 0;
        g_out->messages = g_out->object = 0;
        child = sys(2, 0, 0, 0, 0, 0, 0);
        if (child < 0) die("fork");
        if (!child) { sys(27, 60, 0, 0, 0, 0, 0); run(entry); }
        answer(child);
    }
}
__asm__(".globl _start\n_start: mov %esp, %eax\n push %eax\n call start\n");

/* compiler: ee-gcc2.9-991111 */
/* scePad2CreateSocket-style open of a pad socket: rejects a buffer that is not
 * 64-byte aligned, copies the caller's parameters (or zeroes them when none are
 * given), marks the request as enabled and asks the driver for a socket using the
 * buffer's two 0x80-byte halves.  On success the socket slot is marked in use,
 * remembers its buffer and has that buffer initialised; the socket number (or the
 * driver's negative error) is returned. */
typedef struct { char b[16]; } Name;
typedef struct { int mode; int b; int c; int d; Name name; } SocketParam;
typedef struct { int mode; int enable; int b; int c; int d; Name name; } SocketRequest;
typedef struct Socket {
    int state;
    int unk4;
    int unk8;
    int unkC;
    void *buf;
    char pad[0x334 - 0x14];
} Socket;

extern Socket D_0087FA80[16];
extern char D_006CF398[];
void func_005B0750(const char *, ...);
int func_0058FB38(SocketRequest *, void *, void *);
void func_0058F2D0(int);

int func_0058EDA8(SocketParam *param, void *addr)
{
    SocketRequest r;
    int s;

    if ((unsigned int)addr & 0x3F) {
        func_005B0750(D_006CF398);
        return -1;
    }
    if (param) {
        r.mode = param->mode;
        r.b = param->b;
        r.c = param->c;
        r.d = param->d;
        r.name = param->name;
    } else {
        r.mode = 0;
        r.b = 0;
        r.c = 0;
        r.d = 0;
        r.name.b[0] = 0;
    }
    r.mode |= 1;
    r.enable = 1;
    s = func_0058FB38(&r, addr, (char *)addr + 0x80);
    if (s < 0)
        return s;
    D_0087FA80[s].state = 1;
    D_0087FA80[s].buf = addr;
    func_0058F2D0(s);
    return s;
}

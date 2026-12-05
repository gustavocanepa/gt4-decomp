/* compiler: ee-gcc2.9-991111 */
/* NOT MATCHING: 7 of 66 instructions differ. Not part of the build. */
typedef struct { char b[16]; } B16;
typedef struct { int mode; int b; int c; int d; B16 name; } Arg;
typedef struct { int mode; int one; int b; int c; int d; B16 name; } Req;
typedef struct Port {
    int state;
    int unk4;
    int unk8;
    int unkC;
    int port;
    char pad[0x334 - 0x14];
} Port;

extern Port D_0087FA80[];
extern char D_006CF398[];
void func_005B0750(const char *, ...);
int func_0058FB38(Req *, int, int);
void func_0058F2D0(int);

int func_0058EDA8(Arg *arg, int port)
{
    Req r;
    int one;
    int s;

    if (port & 0x3F) {
        func_005B0750(D_006CF398);
        return -1;
    }
    if (arg) {
        r.mode = arg->mode;
        r.b = arg->b;
        r.c = arg->c;
        r.d = arg->d;
        r.name = arg->name;
    } else {
        r.mode = 0;
        r.b = 0;
        r.c = 0;
        r.d = 0;
        r.name.b[0] = 0;
    }
    one = 1;
    r.mode |= 1;
    r.one = one;
    s = func_0058FB38(&r, port, port + 0x80);
    if (s < 0)
        return s;
    D_0087FA80[s].port = port;
    D_0087FA80[s].state = one;
    func_0058F2D0(s);
    return s;
}

/* NOT MATCHING: 14 of 100 instructions differ. Not part of the build.
 * D372: upstream #245 form with the message fields stored in offset order (h30 before h32/w34);
 * as written upstream (h30 stored last, a non-sequential store order) it is 6 of 100. */
/* NOT MATCHING: 6 of 100 instructions differ (reported by contributor). Not part of the build. */
/* Starts a network request: returns -5, -6 or -10 if the library is not ready, records the callback and
   the caller's settings in the library state, builds the 0x28-byte message (arguments, the global
   20-byte block and the size as count * unit) and sends it with func_0050B460. Returns 0 on success
   and -7 if the send fails. Names are inferred. */
struct Cfg {
    signed char b0;
    char b1;
    short h2;
    unsigned short h4;
    unsigned short h6;
};
struct Blob {
    int d[5];
};
struct Msg {
    struct Net *w0;
    Blob blob;
    int w28;
    int w2C;
    short h30;
    unsigned short h32;
    int w34;
};
extern int D_00853538;
extern char D_00853540[];
extern int D_0064A234;
extern int D_0064A22C;
extern int D_0064A244;
extern int D_0064A214;
extern Blob D_0064A200;
struct Obj;
struct Result;
struct Net;
typedef void (*Reply)(int, int, int, Obj *);
typedef void (*Callback)(int, Result *, int);
extern "C" void func_005087D0(int, int, int, Obj *);
extern Reply D_0064A2FC;
extern Callback D_0064A2E0;
extern "C" int func_0050A958(void);
extern "C" int func_0050A968(void);
extern "C" int func_0050B460(int, int, int, Msg *);
extern "C" int func_0053B310(char *, unsigned *);

extern "C" int func_00508488(int arg0, Cfg cfg, Callback arg2, Net *arg3) {
    Msg m;
    unsigned sp40;
    if (D_00853538 == 0 || func_0050A968() != 1) return -5;
    if (func_0050A958() == 0) return -6;
    if (D_0064A234 == 5) {
        func_0053B310(D_00853540, &sp40);
        if (sp40 >= 0x1F) D_0064A234 = 3;
        else return -10;
    }
    D_0064A2FC = func_005087D0;
    D_0064A2E0 = arg2;
    D_0064A22C = cfg.h2;
    D_0064A244 = 1;
    if (cfg.b0 != 0) D_0064A234 = 1;
    m.w0 = arg3;
    m.blob = D_0064A200;
    m.w28 = D_0064A214;
    m.w2C = 2;
    m.h30 = cfg.h4 * cfg.h6;
    m.h32 = cfg.h6;
    m.w34 = arg0;
    return func_0050B460(1, 0xE0, 0x28, &m) == 0 ? 0 : -7;
}

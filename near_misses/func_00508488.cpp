/* NOT MATCHING: 40 of 100 instructions differ. Not part of the build.
 * Left: retail if-converts the cfg.b0 flag (reloads D_0064A234, xori 0, movn) after the blob copy,
 * and stores the request globals in the order 2FC, 2E0, 22C, 234, 244. The oracle reports two
 * order decisions: an anti dependence between the -6 return and the D_0064A234 == 5 test, and a
 * data dependence between m.h32 = cfg.h6 and the blob copy. */
/* Twin of func_00508618 for request 0xE0: checks the session state, stores the callback and
 * config into the request globals, then sends a 0x28-byte message. */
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
    int w0;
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
extern int D_0064A2E0;
extern void *D_0064A2FC;
extern int D_0064A22C;
extern int D_0064A244;
extern int D_0064A214;
extern Blob D_0064A200;
extern "C" void func_005087D0(void);
extern "C" int func_0050A958(void);
extern "C" int func_0050A968(void);
extern "C" int func_0050B460(int, int, int, Msg *);
extern "C" void func_0053B310(char *, unsigned *);

extern "C" int func_00508488(int arg0, Cfg cfg, int arg2, int arg3) {
    Msg m;
    unsigned sp40;
    if (D_00853538 == 0 || func_0050A968() != 1) return -5;
    if (func_0050A958() == 0) return -6;
    if (D_0064A234 == 5) {
        func_0053B310(D_00853540, &sp40);
        if (sp40 < 0x1F) return -10;
        D_0064A234 = 3;
    }
    D_0064A244 = 1;
    D_0064A2E0 = arg2;
    D_0064A2FC = (void *)func_005087D0;
    D_0064A22C = cfg.h2;
    if (cfg.b0 != 0) D_0064A234 = 1;
    m.w0 = arg3;
    m.blob = D_0064A200;
    m.w28 = D_0064A214;
    m.w2C = 2;
    m.h32 = cfg.h6;
    m.w34 = arg0;
    m.h30 = cfg.h4 * cfg.h6;
    return func_0050B460(1, 0xE0, 0x28, &m) == 0 ? 0 : -7;
}

/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 2 of 82 instructions differ. Not part of the build. */
/* PARKED 2026-12-08: store order and field types are not the lever (see knowledge/attempts.jsonl R48). */
/* Printer media object setup: default fields, photo path, zeroed job state, work buffer and
   the EPSON printer driver module (host build or cdrom build chosen by the device prefix). */
struct Media {
    int f0, f4, f8, fC, f10;
    float f14;
    int f18, f1C;
    int f20[7];
    int f3C, f40, f44, f48, f4C, f50, f54, f58, f5C, f60;
     int f64;
     int f68;
    int f6C, f70, f74, f78;
};
extern "C" {
int func_001CB1D0(int *, const char *);
int func_00554350(void);
int func_00554620(int);
int func_00575E60(int, int);
int func_00578B50(unsigned int, int);
void func_00101C50(int, int, int, int);
int func_00594470(const char *, const char *, int);
int func_00576F70(const char *, const char *, int, int, int *);
}
extern const char D_0068BAE8[];
extern const char D_00693F00[];
extern const char D_00693F20[];
extern const char D_00693F28[];
extern const char D_00693F38[];
static inline void init(Media *m, const char *dev) {
    int loc;
    int r;
    m->f4 = 4; m->f8 = 8; m->fC = 1; m->f10 = 0; m->f14 = 3.0f; m->f18 = 1; m->f1C = 1;
    func_001CB1D0(m->f20, D_00693F00);
    m->f3C = 0;
    m->f48 = 0;
    m->f40 = 0;
    m->f4C = 0;
    m->f44 = 0;
    m->f50 = 0;
    m->f54 = 0;
    m->f58 = 0;
    m->f5C = 0;
    m->f60 = 0;
    m->f64 = 0;
    m->f68 = -1;
    m->f6C = -1;
    m->f70 = 0;
    m->f74 = 0;
    m->f78 = 0;
    func_00554620(func_00554350());
    m->f64 = func_00575E60(0x100, 0x166666);
    func_00101C50(func_00578B50(1, -1), m->f64, 0x166666, 0x20);
    r = func_00594470(dev, D_00693F20, 4);
    loc = -10;
    m->f68 = func_00576F70(dev, r == 0 ? D_00693F28 : D_00693F38, 0, 0, &loc);
}
extern "C" void func_001C9468(Media *m) {
    init(m, D_0068BAE8);
}

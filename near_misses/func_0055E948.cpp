/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 11 of 60 instructions differ. Not part of the build. */
typedef unsigned char u8;
struct Tap { char pad0[8]; int a; short b; short c; };           /* 16 bytes, first at +8 of the bank */
struct Bank {
    Tap taps[24];                    /* 0x000 */
    char pad180[8];
    short s188, s18A, s18C, s18E, s190, s192;
    char pad194[0xC];
    int f1A0; int pad1A4; int f1A8; int pad1AC; int f1B0; char pad1B4[0xC];
    char pad1C0; u8 f1C1; char pad1C2; u8 f1C3; char pad1C4[8]; int f1CC;
};
extern "C" void *func_005A48D8(void *, int, int);
extern "C" void func_0055E948(char *self) {
    func_005A48D8(self, 0, 0x3B8);
    int n = 0;
    int off = 0;
    for (; n < 2; n++, off += 0x1D0) {
        char *bank = self + off;
        Tap *t = (Tap *)(bank + 8);
        for (int i = 23; i >= 0; i--, t++) {
            t->a = 0x5000;
            t->b = 0xF;
            t->c = 0x2000;
        }
        *(int *)(bank + 0x1A0) = 0xFFFFFF;
        *(int *)(bank + 0x1A8) = 0xFFFFFF;
        *(short *)(bank + 0x188) = 0x3FFF;
        *(short *)(bank + 0x18A) = 0x3FFF;
        *(short *)(bank + 0x18C) = 0x7FFF;
        *(short *)(bank + 0x18E) = 0x7FFF;
        *(u8 *)(bank + 0x1C1) = 1;
        *(u8 *)(bank + 0x1C3) = 4;
        if (n == 0) {
            *(int *)(bank + 0x1B0) = 0xFC0;
            *(int *)(bank + 0x1CC) = 0x1DFFFF;
        } else {
            *(int *)(bank + 0x1CC) = 0x1FFFFF;
            *(int *)(bank + 0x1B0) = 0xFCC;
            *(short *)(bank + 0x190) = 0x7FFF;
            *(short *)(bank + 0x192) = 0x7FFF;
        }
    }
}

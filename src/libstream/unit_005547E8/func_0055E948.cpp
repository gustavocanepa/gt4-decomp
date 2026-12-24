/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Resets the two 0x1D0-byte banks after clearing the block. Each bank is held as a reference
   (g++ sets a reference twice at expansion, so loop.c does not strength-reduce self + n*0x1D0;
   only the n*0x1D0 offset is reduced and its init lands after the hoisted constants). */
typedef unsigned char u8;
struct Tap { char pad0[8]; int a; short b; short c; };           /* 16 bytes, first at +8 of the bank */
struct Bank {
    char pad0[8];
    Tap taps[24];                    /* 0x008 */
    short s188, s18A, s18C, s18E, s190, s192;
    char pad194[0xC];
    int f1A0; int pad1A4; int f1A8; int pad1AC; int f1B0; char pad1B4[0xC];
    char pad1C0; u8 f1C1; char pad1C2; u8 f1C3; char pad1C4[8]; int f1CC;
};
extern "C" void *func_005A48D8(void *, int, int);
extern "C" void func_0055E948(char *self) {
    func_005A48D8(self, 0, 0x3B8);
    for (int n = 0; n < 2; n++) {
        Bank &b = ((Bank *)self)[n];
        Tap *t = b.taps;
        for (int i = 23; i >= 0; i--, t++) {
            t->a = 0x5000;
            t->b = 0xF;
            t->c = 0x2000;
        }
        b.f1A0 = 0xFFFFFF;
        b.f1A8 = 0xFFFFFF;
        b.s188 = 0x3FFF;
        b.s18A = 0x3FFF;
        b.s18C = 0x7FFF;
        b.s18E = 0x7FFF;
        b.f1C1 = 1;
        b.f1C3 = 4;
        if (n == 0) {
            b.f1B0 = 0xFC0;
            b.f1CC = 0x1DFFFF;
        } else {
            b.f1B0 = 0xFCC;
            b.s190 = 0x7FFF;
            b.s192 = 0x7FFF;
            b.f1CC = 0x1FFFFF;
        }
    }
}

#include "types.h"

struct Obj {
    char pad[0x8];
    f32 unk8;
    f32 unkC;
    f32 unk10;
};

extern "C" void race__writeFloatTripleAt0x10_0x8_0xC(Obj *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk8 = fparg0;
    arg0->unkC = fparg1;
    arg0->unk10 = fparg2;
}

#include "types.h"

struct Obj {
    char pad[0x1C];
    f32 unk1C;
    f32 unk20;
    f32 unk24;
};

extern "C" void race__writeFloatTripleAt0x24_0x1C_0x20(Obj *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk1C = fparg0;
    arg0->unk20 = fparg1;
    arg0->unk24 = fparg2;
}

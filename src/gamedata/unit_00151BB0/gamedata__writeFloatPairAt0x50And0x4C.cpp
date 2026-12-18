#include "types.h"

struct Obj {
    char pad[0x4C];
    f32 unk4C;
    f32 unk50;
};

extern "C" void gamedata__writeFloatPairAt0x50And0x4C(Obj *arg0, f32 fparg0) {
    arg0->unk4C = fparg0;
    arg0->unk50 = fparg0;
}

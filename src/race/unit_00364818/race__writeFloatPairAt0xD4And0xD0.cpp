#include "types.h"

struct Obj {
    char pad[0xD0];
    f32 unkD0;
    f32 unkD4;
};

extern "C" void race__writeFloatPairAt0xD4And0xD0(Obj *arg0, f32 fparg0, f32 fparg1) {
    arg0->unkD0 = fparg0;
    arg0->unkD4 = fparg1;
}

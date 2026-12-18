#include "types.h"

struct Obj { char pad[0x54]; f32 unk54; };

extern "C" void race__writeFloatAt0x54Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk54 = fparg0;
}

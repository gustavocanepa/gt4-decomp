#include "types.h"

struct Obj { char pad[0x60]; f32 unk60; };

extern "C" void race__writeFloatAt0x60Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk60 = fparg0;
}

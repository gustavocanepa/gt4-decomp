#include "types.h"

struct Obj { char pad[0x8]; f32 unk8; };

extern "C" void race__writeFloatAt0x8Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk8 = fparg0;
}

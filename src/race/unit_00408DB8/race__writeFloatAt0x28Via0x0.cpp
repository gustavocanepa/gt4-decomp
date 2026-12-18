#include "types.h"

struct Obj { char pad[0x28]; f32 unk28; };

extern "C" void race__writeFloatAt0x28Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk28 = fparg0;
}

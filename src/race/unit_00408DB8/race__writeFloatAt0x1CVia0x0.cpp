#include "types.h"

struct Obj { char pad[0x1C]; f32 unk1C; };

extern "C" void race__writeFloatAt0x1CVia0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk1C = fparg0;
}

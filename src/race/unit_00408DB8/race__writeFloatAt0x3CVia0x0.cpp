#include "types.h"

struct Obj { char pad[0x3C]; f32 unk3C; };

extern "C" void race__writeFloatAt0x3CVia0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk3C = fparg0;
}

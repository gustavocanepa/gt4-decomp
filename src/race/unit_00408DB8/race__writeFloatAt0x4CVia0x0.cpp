#include "types.h"

struct Obj { char pad[0x4C]; f32 unk4C; };

extern "C" void race__writeFloatAt0x4CVia0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk4C = fparg0;
}

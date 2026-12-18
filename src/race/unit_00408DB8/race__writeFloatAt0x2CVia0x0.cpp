#include "types.h"

struct Obj { char pad[0x2C]; f32 unk2C; };

extern "C" void race__writeFloatAt0x2CVia0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk2C = fparg0;
}

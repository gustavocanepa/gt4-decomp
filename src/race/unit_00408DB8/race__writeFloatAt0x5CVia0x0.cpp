#include "types.h"

struct Obj { char pad[0x5C]; f32 unk5C; };

extern "C" void race__writeFloatAt0x5CVia0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk5C = fparg0;
}

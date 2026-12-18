#include "types.h"

struct Obj { char pad[0x64]; f32 unk64; };

extern "C" void race__writeFloatAt0x64Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk64 = fparg0;
}

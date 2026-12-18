#include "types.h"

struct Obj { char pad[0x18]; f32 unk18; };

extern "C" void race__writeFloatAt0x18Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk18 = fparg0;
}

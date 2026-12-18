#include "types.h"

struct Obj { char pad[0x14]; f32 unk14; };

extern "C" void race__writeFloatAt0x14Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk14 = fparg0;
}

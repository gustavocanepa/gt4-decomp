#include "types.h"

struct Obj { char pad[0x38]; f32 unk38; };

extern "C" void race__writeFloatAt0x38Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk38 = fparg0;
}

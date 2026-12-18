#include "types.h"

struct Obj { char pad[0x44]; f32 unk44; };

extern "C" void race__writeFloatAt0x44Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk44 = fparg0;
}

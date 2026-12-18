#include "types.h"

struct Obj { char pad[0x40]; f32 unk40; };

extern "C" void race__writeFloatAt0x40Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk40 = fparg0;
}

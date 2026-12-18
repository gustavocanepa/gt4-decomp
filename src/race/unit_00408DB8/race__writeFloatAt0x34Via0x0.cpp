#include "types.h"

struct Obj { char pad[0x34]; f32 unk34; };

extern "C" void race__writeFloatAt0x34Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk34 = fparg0;
}

#include "types.h"

struct Obj { char pad[0x24]; f32 unk24; };

extern "C" void race__writeFloatAt0x24Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk24 = fparg0;
}

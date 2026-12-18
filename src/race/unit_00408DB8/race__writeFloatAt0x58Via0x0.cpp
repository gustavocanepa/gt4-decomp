#include "types.h"

struct Obj { char pad[0x58]; f32 unk58; };

extern "C" void race__writeFloatAt0x58Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk58 = fparg0;
}

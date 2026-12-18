#include "types.h"

struct Obj { char pad[0x30]; f32 unk30; };

extern "C" void race__writeFloatAt0x30Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk30 = fparg0;
}

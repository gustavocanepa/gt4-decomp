#include "types.h"

struct Obj { char pad[0x10]; f32 unk10; };

extern "C" void race__writeFloatAt0x10Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk10 = fparg0;
}

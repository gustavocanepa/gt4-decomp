#include "types.h"

struct Obj { char pad[0x50]; f32 unk50; };

extern "C" void race__writeFloatAt0x50Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk50 = fparg0;
}

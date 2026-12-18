#include "types.h"

struct Obj { char pad[0x48]; f32 unk48; };

extern "C" void race__writeFloatAt0x48Via0x0(Obj **arg0, f32 fparg0) {
    (*arg0)->unk48 = fparg0;
}

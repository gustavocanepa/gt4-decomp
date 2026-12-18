#include "types.h"

struct Obj { char pad[4]; s32 unk4; };

extern "C" void race__writeWordAt0x4Via0x0(Obj **arg0, s32 arg1) {
    (*arg0)->unk4 = arg1;
}

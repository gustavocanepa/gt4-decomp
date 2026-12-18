#include "types.h"

struct Obj { char pad[8]; s32 unk8; };

extern "C" void race__writeWordAt0x8Via0x0(Obj **arg0, s32 arg1) {
    (*arg0)->unk8 = arg1;
}

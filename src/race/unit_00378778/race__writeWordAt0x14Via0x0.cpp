#include "types.h"

struct Obj { char pad[0x14]; s32 unk14; };

extern "C" void race__writeWordAt0x14Via0x0(Obj **arg0, s32 arg1) {
    (*arg0)->unk14 = arg1;
}

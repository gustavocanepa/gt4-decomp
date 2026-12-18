#include "gt4/mDnasInst.h"
typedef int s32;

extern "C" int online__readWordFromGlobal0x618DA8(void) throw();

extern "C" void mDnasInst__virtual_09(struct mDnasInst *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        online__readWordFromGlobal0x618DA8();
    }
}

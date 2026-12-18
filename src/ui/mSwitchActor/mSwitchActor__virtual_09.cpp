#include "gt4/mSwitchActor.h"
typedef int s32;

extern "C" int ui__readWordFromGlobal0x619A78(void) throw();

extern "C" void mSwitchActor__virtual_09(struct mSwitchActor *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        ui__readWordFromGlobal0x619A78();
    }
}

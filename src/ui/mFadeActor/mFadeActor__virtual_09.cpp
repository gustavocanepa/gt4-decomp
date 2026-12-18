#include "gt4/mFadeActor.h"
typedef int s32;

extern "C" int ui__readWordFromGlobal0x618FD0(void) throw();

extern "C" void mFadeActor__virtual_09(struct mFadeActor *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        ui__readWordFromGlobal0x618FD0();
    }
}

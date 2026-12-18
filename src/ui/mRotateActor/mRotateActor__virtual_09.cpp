#include "gt4/mRotateActor.h"
typedef int s32;

extern "C" int ui__readWordFromGlobal0x619940(void) throw();

extern "C" void mRotateActor__virtual_09(struct mRotateActor *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        ui__readWordFromGlobal0x619940();
    }
}

#include "gt4/mMagnifyActor.h"
typedef int s32;

extern "C" int ui__readWordFromGlobal0x619878(void) throw();

extern "C" void mMagnifyActor__virtual_09(struct mMagnifyActor *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        ui__readWordFromGlobal0x619878();
    }
}

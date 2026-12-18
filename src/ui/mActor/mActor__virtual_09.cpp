#include "gt4/mActor.h"
typedef int s32;

extern "C" int ui__readWordFromGlobal0x618F28(void) throw();

extern "C" void mActor__virtual_09(struct mActor *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        ui__readWordFromGlobal0x618F28();
    }
}

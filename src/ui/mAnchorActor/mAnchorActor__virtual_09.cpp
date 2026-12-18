#include "gt4/mAnchorActor.h"
typedef int s32;

extern "C" int ui__readWordFromGlobal0x619440(void) throw();

extern "C" void mAnchorActor__virtual_09(struct mAnchorActor *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        ui__readWordFromGlobal0x619440();
    }
}

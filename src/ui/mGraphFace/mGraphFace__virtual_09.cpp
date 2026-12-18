#include "gt4/mGraphFace.h"
typedef int s32;

extern "C" int ui__readWordFromGlobal0x619728(void) throw();

extern "C" void mGraphFace__virtual_09(struct mGraphFace *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        ui__readWordFromGlobal0x619728();
    }
}

#include "gt4/mDnas.h"
typedef int s32;

extern "C" int ui__readWordFromGlobal0x6195D8(void) throw();

extern "C" void mDnas__virtual_09(struct mDnas *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        ui__readWordFromGlobal0x6195D8();
    }
}

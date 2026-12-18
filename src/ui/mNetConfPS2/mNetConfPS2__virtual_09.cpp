#include "gt4/mNetConfPS2.h"
typedef int s32;

extern "C" int ui__readWordFromGlobal0x6193F8(void) throw();

extern "C" void mNetConfPS2__virtual_09(struct mNetConfPS2 *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        ui__readWordFromGlobal0x6193F8();
    }
}

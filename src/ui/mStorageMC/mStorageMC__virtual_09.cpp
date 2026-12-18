#include "gt4/mStorageMC.h"
typedef int s32;

extern "C" int ui__readWordFromGlobal0x619410(void) throw();

extern "C" void mStorageMC__virtual_09(struct mStorageMC *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        ui__readWordFromGlobal0x619410();
    }
}

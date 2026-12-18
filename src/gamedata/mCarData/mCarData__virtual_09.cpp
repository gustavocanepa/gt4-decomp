#include "gt4/mCarData.h"
typedef int s32;

extern "C" int gamedata__readWordFromGlobal0x618848(void) throw();

extern "C" void mCarData__virtual_09(struct mCarData *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        gamedata__readWordFromGlobal0x618848();
    }
}

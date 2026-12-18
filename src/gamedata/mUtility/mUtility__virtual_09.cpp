#include "gt4/mUtility.h"
typedef int s32;

extern "C" int gamedata__readWordFromGlobal0x618C00(void) throw();

extern "C" void mUtility__virtual_09(struct mUtility *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        gamedata__readWordFromGlobal0x618C00();
    }
}

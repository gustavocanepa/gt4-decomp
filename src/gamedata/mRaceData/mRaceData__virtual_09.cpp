#include "gt4/mRaceData.h"
typedef int s32;

extern "C" int gamedata__readWordFromGlobal0x618B58(void) throw();

extern "C" void mRaceData__virtual_09(struct mRaceData *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        gamedata__readWordFromGlobal0x618B58();
    }
}

#include "gt4/mPlayerStats.h"
typedef int s32;

extern "C" int gamedata__readWordFromGlobal0x618B10(void) throw();

extern "C" void mPlayerStats__virtual_09(struct mPlayerStats *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        gamedata__readWordFromGlobal0x618B10();
    }
}

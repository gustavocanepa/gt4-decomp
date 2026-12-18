#include "gt4/mMCFileActor.h"
typedef int s32;

extern "C" int gamedata__readWordFromGlobal0x6189B8(void) throw();

extern "C" void mMCFileActor__virtual_09(struct mMCFileActor *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        gamedata__readWordFromGlobal0x6189B8();
    }
}

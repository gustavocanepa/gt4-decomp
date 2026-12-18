#include "gt4/mMemorycardProgress.h"
typedef int s32;

extern "C" int gamedata__readWordFromGlobal0x618A20(void) throw();

extern "C" void mMemorycardProgress__virtual_09(struct mMemorycardProgress *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        gamedata__readWordFromGlobal0x618A20();
    }
}

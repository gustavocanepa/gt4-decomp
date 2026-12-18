#include "gt4/mRunViewer.h"
typedef int s32;

extern "C" int gamedata__readWordFromGlobal0x618BA0(void) throw();

extern "C" void mRunViewer__virtual_09(struct mRunViewer *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        gamedata__readWordFromGlobal0x618BA0();
    }
}

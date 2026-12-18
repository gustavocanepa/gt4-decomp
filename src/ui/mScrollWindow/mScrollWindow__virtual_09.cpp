#include "gt4/mScrollWindow.h"
typedef int s32;

extern "C" int ui__readWordFromGlobal0x6199D0(void) throw();

extern "C" void mScrollWindow__virtual_09(struct mScrollWindow *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        ui__readWordFromGlobal0x6199D0();
    }
}

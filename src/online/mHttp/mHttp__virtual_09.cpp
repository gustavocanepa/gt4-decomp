#include "gt4/mHttp.h"
typedef int s32;

extern "C" int online__readWordFromGlobal0x618D88(void) throw();

extern "C" void mHttp__virtual_09(struct mHttp *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        online__readWordFromGlobal0x618D88();
    }
}

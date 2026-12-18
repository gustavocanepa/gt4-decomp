#include "gt4/mWindowContextPS2.h"
typedef int s32;

extern "C" int ui__readWordFromGlobal0x619390(void) throw();

extern "C" void mWindowContextPS2__virtual_09(struct mWindowContextPS2 *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        ui__readWordFromGlobal0x619390();
    }
}

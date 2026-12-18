#include "gt4/mTextActor.h"
typedef int s32;

extern "C" int ui__readWordFromGlobal0x619A90(void) throw();

extern "C" void mTextActor__virtual_09(struct mTextActor *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        ui__readWordFromGlobal0x619A90();
    }
}

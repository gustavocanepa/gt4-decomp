#include "gt4/mSliderBar.h"
typedef int s32;

extern "C" int ui__readWordFromGlobal0x619A48(void) throw();

extern "C" void mSliderBar__virtual_09(struct mSliderBar *arg0) {
    s32 temp_v0 = arg0->unk8;

    if (temp_v0 == 0) {
        ui__readWordFromGlobal0x619A48();
    }
}

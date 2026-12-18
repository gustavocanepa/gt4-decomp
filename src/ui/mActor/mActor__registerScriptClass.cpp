#include "types.h"

extern s32 D_00618F28;

extern "C" void mActor__InitClass(s32 arg0);

extern "C" void mActor__registerScriptClass(void) {
    mActor__InitClass(D_00618F28);
}

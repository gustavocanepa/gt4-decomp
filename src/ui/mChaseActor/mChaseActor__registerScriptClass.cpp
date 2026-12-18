#include "types.h"

extern s32 D_00619548;

extern "C" void mChaseActor__InitClass(s32 arg0);

extern "C" void mChaseActor__registerScriptClass(void) {
    mChaseActor__InitClass(D_00619548);
}

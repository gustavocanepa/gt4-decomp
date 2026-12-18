#include "types.h"

extern s32 D_00618FD0;

extern "C" void mFadeActor__InitClass(s32 arg0);

extern "C" void mFadeActor__registerScriptClass(void) {
    mFadeActor__InitClass(D_00618FD0);
}

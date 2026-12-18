#include "types.h"

extern s32 D_006199D0;

extern "C" void mScrollWindow__InitClass(s32 arg0);

extern "C" void mScrollWindow__registerScriptClass(void) {
    mScrollWindow__InitClass(D_006199D0);
}

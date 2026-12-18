#include "types.h"

extern s32 D_006197A0;

extern "C" void mKeyEvent__InitClass(s32 arg0);

extern "C" void mKeyEvent__registerScriptClass(void) {
    mKeyEvent__InitClass(D_006197A0);
}

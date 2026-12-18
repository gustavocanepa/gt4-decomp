#include "types.h"

extern s32 D_00619728;

extern "C" void mGraphFace__InitClass(s32 arg0);

extern "C" void mGraphFace__registerScriptClass(void) {
    mGraphFace__InitClass(D_00619728);
}

#include "types.h"

extern s32 D_00619A90;

extern "C" void mTextActor__InitClass(s32 arg0);

extern "C" void mTextActor__registerScriptClass(void) {
    mTextActor__InitClass(D_00619A90);
}

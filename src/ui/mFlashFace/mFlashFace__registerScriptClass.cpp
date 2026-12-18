#include "types.h"

extern s32 mFlashFace__ClassID_;

extern "C" void mFlashFace__InitClass(s32 arg0);

extern "C" void mFlashFace__registerScriptClass(void) {
    mFlashFace__InitClass(mFlashFace__ClassID_);
}

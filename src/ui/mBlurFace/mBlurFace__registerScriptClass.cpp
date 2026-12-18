#include "types.h"

extern s32 mBlurFace__ClassID_;

extern "C" void mBlurFace__InitClass(s32 arg0);

extern "C" void mBlurFace__registerScriptClass(void) {
    mBlurFace__InitClass(mBlurFace__ClassID_);
}

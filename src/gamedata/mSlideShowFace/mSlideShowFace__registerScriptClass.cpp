#include "types.h"

extern s32 mSlideShowFace__ClassID_;

extern "C" void mSlideShowFace__registerNatives(s32 arg0);

extern "C" void mSlideShowFace__registerScriptClass(void) {
    mSlideShowFace__registerNatives(mSlideShowFace__ClassID_);
}

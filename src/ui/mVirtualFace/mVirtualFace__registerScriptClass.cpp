#include "types.h"

extern s32 mVirtualFace__ClassID_;

extern "C" void mVirtualFace__InitClass(s32 arg0);

extern "C" void mVirtualFace__registerScriptClass(void) {
    mVirtualFace__InitClass(mVirtualFace__ClassID_);
}

#include "types.h"

extern s32 mProgressFace__ClassID_;

extern "C" void mProgressFace__InitClass(s32 arg0);

extern "C" void mProgressFace__registerScriptClass(void) {
    mProgressFace__InitClass(mProgressFace__ClassID_);
}

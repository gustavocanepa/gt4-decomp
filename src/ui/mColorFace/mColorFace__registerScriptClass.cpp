#include "types.h"

extern s32 mColorFace__ClassID_;

extern "C" void mColorFace__registerNatives(s32 arg0);

extern "C" void mColorFace__registerScriptClass(void) {
    mColorFace__registerNatives(mColorFace__ClassID_);
}

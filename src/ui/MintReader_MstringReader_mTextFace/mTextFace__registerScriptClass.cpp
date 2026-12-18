#include "types.h"

extern s32 mTextFace__ClassID_;

extern "C" void mTextFace__registerNatives(s32 arg0);

extern "C" void mTextFace__registerScriptClass(void) {
    mTextFace__registerNatives(mTextFace__ClassID_);
}

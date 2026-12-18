#include "types.h"

extern s32 mTextBoxFace__ClassID_;

extern "C" void mTextBoxFace__registerNatives(s32 arg0);

extern "C" void mTextBoxFace__registerScriptClass(void) {
    mTextBoxFace__registerNatives(mTextBoxFace__ClassID_);
}

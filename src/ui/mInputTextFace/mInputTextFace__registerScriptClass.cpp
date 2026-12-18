#include "types.h"

extern s32 mInputTextFace__ClassID_;

extern "C" void mInputTextFace__registerNatives(s32 arg0);

extern "C" void mInputTextFace__registerScriptClass(void) {
    mInputTextFace__registerNatives(mInputTextFace__ClassID_);
}

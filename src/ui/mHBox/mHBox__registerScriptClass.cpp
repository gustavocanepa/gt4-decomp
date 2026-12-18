#include "types.h"

extern s32 mHBox__ClassID_;

extern "C" void mHBox__registerNatives(s32 arg0);

extern "C" void mHBox__registerScriptClass(void) {
    mHBox__registerNatives(mHBox__ClassID_);
}

#include "types.h"

extern s32 mCancelEvent__ClassID_;

extern "C" void mCancelEvent__registerNatives(s32 arg0);

extern "C" void mCancelEvent__registerScriptClass(void) {
    mCancelEvent__registerNatives(mCancelEvent__ClassID_);
}

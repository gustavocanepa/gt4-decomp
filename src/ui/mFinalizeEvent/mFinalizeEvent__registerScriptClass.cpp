#include "types.h"

extern s32 mFinalizeEvent__ClassID_;

extern "C" void mFinalizeEvent__registerNatives(s32 arg0);

extern "C" void mFinalizeEvent__registerScriptClass(void) {
    mFinalizeEvent__registerNatives(mFinalizeEvent__ClassID_);
}

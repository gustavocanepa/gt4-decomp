#include "types.h"

extern s32 mFBox__ClassID_;

extern "C" void mFBox__registerNatives(s32 arg0);

extern "C" void mFBox__registerScriptClass(void) {
    mFBox__registerNatives(mFBox__ClassID_);
}

#include "types.h"

extern s32 mGame__ClassID_;

extern "C" void mGame__registerNatives(s32 arg0);

extern "C" void mGame__registerScriptClass(void) {
    mGame__registerNatives(mGame__ClassID_);
}

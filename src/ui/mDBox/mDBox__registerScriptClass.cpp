#include "types.h"

extern s32 mDBox__ClassID_;

extern "C" void mDBox__registerNatives(s32 arg0);

extern "C" void mDBox__registerScriptClass(void) {
    mDBox__registerNatives(mDBox__ClassID_);
}

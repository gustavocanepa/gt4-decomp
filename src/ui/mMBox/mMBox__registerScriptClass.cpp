#include "types.h"

extern s32 mMBox__ClassID_;

extern "C" void mMBox__registerNatives(s32 arg0);

extern "C" void mMBox__registerScriptClass(void) {
    mMBox__registerNatives(mMBox__ClassID_);
}

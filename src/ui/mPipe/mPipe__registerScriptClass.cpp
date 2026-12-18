#include "types.h"

extern s32 mPipe__ClassID_;

extern "C" void mPipe__registerNatives(s32 arg0);

extern "C" void mPipe__registerScriptClass(void) {
    mPipe__registerNatives(mPipe__ClassID_);
}

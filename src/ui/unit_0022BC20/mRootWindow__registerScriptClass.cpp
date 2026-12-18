#include "types.h"

extern s32 mRootWindow__ClassID_;

extern "C" void mRootWindow__registerNatives(s32 arg0);

extern "C" void mRootWindow__registerScriptClass(void) {
    mRootWindow__registerNatives(mRootWindow__ClassID_);
}

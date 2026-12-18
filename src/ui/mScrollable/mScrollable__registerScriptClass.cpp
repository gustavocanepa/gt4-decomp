#include "types.h"

extern s32 mScrollable__ClassID_;

extern "C" void mScrollable__registerNatives(s32 arg0);

extern "C" void mScrollable__registerScriptClass(void) {
    mScrollable__registerNatives(mScrollable__ClassID_);
}

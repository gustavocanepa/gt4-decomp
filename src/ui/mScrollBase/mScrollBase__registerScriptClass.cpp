#include "types.h"

extern s32 mScrollBase__ClassID_;

extern "C" void mScrollBase__registerNatives(s32 arg0);

extern "C" void mScrollBase__registerScriptClass(void) {
    mScrollBase__registerNatives(mScrollBase__ClassID_);
}

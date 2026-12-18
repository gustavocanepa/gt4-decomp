#include "types.h"

extern s32 mScrollBox__ClassID_;

extern "C" void mScrollBox__registerNatives(s32 arg0);

extern "C" void mScrollBox__registerScriptClass(void) {
    mScrollBox__registerNatives(mScrollBox__ClassID_);
}

#include "types.h"

extern s32 mScrollArrow__ClassID_;

extern "C" void mScrollArrow__registerNatives(s32 arg0);

extern "C" void mScrollArrow__registerScriptClass(void) {
    mScrollArrow__registerNatives(mScrollArrow__ClassID_);
}

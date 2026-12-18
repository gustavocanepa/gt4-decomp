#include "types.h"

extern s32 mQuickWork__ClassID_;

extern "C" void mQuickWork__registerNatives(s32 arg0);

extern "C" void mQuickWork__registerScriptClass(void) {
    mQuickWork__registerNatives(mQuickWork__ClassID_);
}

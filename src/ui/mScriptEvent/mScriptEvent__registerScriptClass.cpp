#include "types.h"

extern s32 mScriptEvent__ClassID_;

extern "C" void mScriptEvent__registerNatives(s32 arg0);

extern "C" void mScriptEvent__registerScriptClass(void) {
    mScriptEvent__registerNatives(mScriptEvent__ClassID_);
}

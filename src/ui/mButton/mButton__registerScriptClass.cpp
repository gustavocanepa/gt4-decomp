#include "types.h"

extern s32 mButton__ClassID_;

extern "C" void mButton__registerNatives(s32 arg0);

extern "C" void mButton__registerScriptClass(void) {
    mButton__registerNatives(mButton__ClassID_);
}

#include "types.h"

extern s32 mFunctionEvent__ClassID_;

extern "C" void mFunctionEvent__registerNatives(s32 arg0);

extern "C" void mFunctionEvent__registerScriptClass(void) {
    mFunctionEvent__registerNatives(mFunctionEvent__ClassID_);
}

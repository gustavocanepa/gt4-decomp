#include "types.h"

extern s32 mButtonReleaseEvent__ClassID_;

extern "C" void mButtonReleaseEvent__registerNatives(s32 arg0);

extern "C" void mButtonReleaseEvent__registerScriptClass(void) {
    mButtonReleaseEvent__registerNatives(mButtonReleaseEvent__ClassID_);
}

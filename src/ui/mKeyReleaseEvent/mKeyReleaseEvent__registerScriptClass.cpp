#include "types.h"

extern s32 mKeyReleaseEvent__ClassID_;

extern "C" void mKeyReleaseEvent__registerNatives(s32 arg0);

extern "C" void mKeyReleaseEvent__registerScriptClass(void) {
    mKeyReleaseEvent__registerNatives(mKeyReleaseEvent__ClassID_);
}

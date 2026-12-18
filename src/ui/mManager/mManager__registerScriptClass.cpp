#include "types.h"

extern s32 mManager__ClassID_;

extern "C" void mManager__registerNatives(s32 arg0);

extern "C" void mManager__registerScriptClass(void) {
    mManager__registerNatives(mManager__ClassID_);
}

#include "types.h"

extern s32 mActivateEvent__ClassID_;

extern "C" void mActivateEvent__registerNatives(s32 arg0);

extern "C" void mActivateEvent__registerScriptClass(void) {
    mActivateEvent__registerNatives(mActivateEvent__ClassID_);
}

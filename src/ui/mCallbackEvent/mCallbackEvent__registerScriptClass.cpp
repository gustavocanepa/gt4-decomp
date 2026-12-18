#include "types.h"

extern s32 mCallbackEvent__ClassID_;

extern "C" void mCallbackEvent__registerNatives(s32 arg0);

extern "C" void mCallbackEvent__registerScriptClass(void) {
    mCallbackEvent__registerNatives(mCallbackEvent__ClassID_);
}

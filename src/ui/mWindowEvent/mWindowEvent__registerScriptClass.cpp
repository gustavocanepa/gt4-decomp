#include "types.h"

extern s32 mWindowEvent__ClassID_;

extern "C" void mWindowEvent__registerNatives(s32 arg0);

extern "C" void mWindowEvent__registerScriptClass(void) {
    mWindowEvent__registerNatives(mWindowEvent__ClassID_);
}

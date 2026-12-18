#include "types.h"

extern s32 mKeyboardBox__ClassID_;

extern "C" void mKeyboardBox__registerNatives(s32 arg0);

extern "C" void mKeyboardBox__registerScriptClass(void) {
    mKeyboardBox__registerNatives(mKeyboardBox__ClassID_);
}

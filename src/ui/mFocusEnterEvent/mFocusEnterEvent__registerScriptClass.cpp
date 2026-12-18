#include "types.h"

extern s32 mFocusEnterEvent__ClassID_;

extern "C" void mFocusEnterEvent__registerNatives(s32 arg0);

extern "C" void mFocusEnterEvent__registerScriptClass(void) {
    mFocusEnterEvent__registerNatives(mFocusEnterEvent__ClassID_);
}

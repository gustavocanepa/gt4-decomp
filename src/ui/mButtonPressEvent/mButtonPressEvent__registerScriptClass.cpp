#include "types.h"

extern s32 mButtonPressEvent__ClassID_;

extern "C" void mButtonPressEvent__registerNatives(s32 arg0);

extern "C" void mButtonPressEvent__registerScriptClass(void) {
    mButtonPressEvent__registerNatives(mButtonPressEvent__ClassID_);
}

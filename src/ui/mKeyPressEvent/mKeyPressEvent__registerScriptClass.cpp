#include "types.h"

extern s32 mKeyPressEvent__ClassID_;

extern "C" void mKeyPressEvent__registerNatives(s32 arg0);

extern "C" void mKeyPressEvent__registerScriptClass(void) {
    mKeyPressEvent__registerNatives(mKeyPressEvent__ClassID_);
}

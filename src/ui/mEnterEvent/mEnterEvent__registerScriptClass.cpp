#include "types.h"

extern s32 mEnterEvent__ClassID_;

extern "C" void mEnterEvent__registerNatives(s32 arg0);

extern "C" void mEnterEvent__registerScriptClass(void) {
    mEnterEvent__registerNatives(mEnterEvent__ClassID_);
}

#include "types.h"

extern s32 mVBox__ClassID_;

extern "C" void mVBox__registerNatives(s32 arg0);

extern "C" void mVBox__registerScriptClass(void) {
    mVBox__registerNatives(mVBox__ClassID_);
}

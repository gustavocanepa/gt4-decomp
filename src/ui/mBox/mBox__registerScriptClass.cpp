#include "types.h"

extern s32 mBox__ClassID_;

extern "C" void mBox__registerNatives(s32 arg0);

extern "C" void mBox__registerScriptClass(void) {
    mBox__registerNatives(mBox__ClassID_);
}

#include "types.h"

extern s32 mSelectBox__ClassID_;

extern "C" void mSelectBox__registerNatives(s32 arg0);

extern "C" void mSelectBox__registerScriptClass(void) {
    mSelectBox__registerNatives(mSelectBox__ClassID_);
}

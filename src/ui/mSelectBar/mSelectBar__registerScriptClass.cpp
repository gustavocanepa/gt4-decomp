#include "types.h"

extern s32 mSelectBar__ClassID_;

extern "C" void mSelectBar__registerNatives(s32 arg0);

extern "C" void mSelectBar__registerScriptClass(void) {
    mSelectBar__registerNatives(mSelectBar__ClassID_);
}

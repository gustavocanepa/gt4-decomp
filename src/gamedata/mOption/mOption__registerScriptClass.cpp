#include "types.h"

extern s32 mOption__ClassID_;

extern "C" void mOption__registerNatives(s32 arg0);

extern "C" void mOption__registerScriptClass(void) {
    mOption__registerNatives(mOption__ClassID_);
}

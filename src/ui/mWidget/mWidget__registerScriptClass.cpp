#include "types.h"

extern s32 mWidget__ClassID_;

extern "C" void mWidget__registerNatives(s32 arg0);

extern "C" void mWidget__registerScriptClass(void) {
    mWidget__registerNatives(mWidget__ClassID_);
}

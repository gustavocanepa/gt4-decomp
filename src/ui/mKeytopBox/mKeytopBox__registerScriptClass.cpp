#include "types.h"

extern s32 mKeytopBox__ClassID_;

extern "C" void mKeytopBox__registerNatives(s32 arg0);

extern "C" void mKeytopBox__registerScriptClass(void) {
    mKeytopBox__registerNatives(mKeytopBox__ClassID_);
}

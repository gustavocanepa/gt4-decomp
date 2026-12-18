#include "types.h"

extern s32 mGpb__ClassID_;

extern "C" void mGpb__registerNatives(s32 arg0);

extern "C" void mGpb__registerScriptClass(void) {
    mGpb__registerNatives(mGpb__ClassID_);
}

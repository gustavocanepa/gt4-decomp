#include "types.h"

extern s32 mBlob__ClassID_;

extern "C" void mBlob__registerNatives(s32 arg0);

extern "C" void mBlob__registerScriptClass(void) {
    mBlob__registerNatives(mBlob__ClassID_);
}

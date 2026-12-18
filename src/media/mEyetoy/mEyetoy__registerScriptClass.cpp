#include "types.h"

extern s32 mEyetoy__ClassID_;

extern "C" void mEyetoy__registerNatives(s32 arg0);

extern "C" void mEyetoy__registerScriptClass(void) {
    mEyetoy__registerNatives(mEyetoy__ClassID_);
}

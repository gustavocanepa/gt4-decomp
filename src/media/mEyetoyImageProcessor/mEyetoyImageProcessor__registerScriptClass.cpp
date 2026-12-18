#include "types.h"

extern s32 mEyetoyImageProcessor__ClassID_;

extern "C" void mEyetoyImageProcessor__registerNatives(s32 arg0);

extern "C" void mEyetoyImageProcessor__registerScriptClass(void) {
    mEyetoyImageProcessor__registerNatives(mEyetoyImageProcessor__ClassID_);
}

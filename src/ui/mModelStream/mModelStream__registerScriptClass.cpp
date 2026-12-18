#include "types.h"

extern s32 mModelStream__ClassID_;

extern "C" void mModelStream__registerNatives(s32 arg0);

extern "C" void mModelStream__registerScriptClass(void) {
    mModelStream__registerNatives(mModelStream__ClassID_);
}

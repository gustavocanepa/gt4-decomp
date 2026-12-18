#include "types.h"

extern s32 mLocale__ClassID_;

extern "C" void mLocale__registerNatives(s32 arg0);

extern "C" void mLocale__registerScriptClass(void) {
    mLocale__registerNatives(mLocale__ClassID_);
}

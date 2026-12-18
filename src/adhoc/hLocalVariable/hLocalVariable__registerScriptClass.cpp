#include "types.h"

extern s32 hLocalVariable__ClassID_;

extern "C" void hLocalVariable__registerNatives(s32 arg0);

extern "C" void hLocalVariable__registerScriptClass(void) {
    hLocalVariable__registerNatives(hLocalVariable__ClassID_);
}

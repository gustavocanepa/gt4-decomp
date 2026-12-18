#include "types.h"

extern s32 hVariable__ClassID_;

extern "C" void hVariable__registerNatives(s32 arg0);

extern "C" void hVariable__registerScriptClass(void) {
    hVariable__registerNatives(hVariable__ClassID_);
}

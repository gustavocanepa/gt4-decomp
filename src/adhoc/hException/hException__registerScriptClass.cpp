#include "types.h"

extern s32 hException__ClassID_;

extern "C" void hException__registerNatives(s32 arg0);

extern "C" void hException__registerScriptClass(void) {
    hException__registerNatives(hException__ClassID_);
}

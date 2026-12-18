#include "types.h"

extern s32 hFunctionObject__ClassID_;

extern "C" void hFunctionObject__registerNatives(s32 arg0);

extern "C" void hFunctionObject__registerScriptClass(void) {
    hFunctionObject__registerNatives(hFunctionObject__ClassID_);
}

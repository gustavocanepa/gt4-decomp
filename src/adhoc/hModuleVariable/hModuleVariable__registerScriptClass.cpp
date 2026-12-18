#include "types.h"

extern s32 hModuleVariable__ClassID_;

extern "C" void hModuleVariable__registerNatives(s32 arg0);

extern "C" void hModuleVariable__registerScriptClass(void) {
    hModuleVariable__registerNatives(hModuleVariable__ClassID_);
}

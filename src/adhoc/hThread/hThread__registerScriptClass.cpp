#include "types.h"

extern s32 hThread__ClassID_;

extern "C" void hThread__registerNatives(s32 arg0);

extern "C" void hThread__registerScriptClass(void) {
    hThread__registerNatives(hThread__ClassID_);
}

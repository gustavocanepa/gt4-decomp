#include "types.h"

extern s32 hModule__ClassID_;

extern "C" void hModule__registerNatives(s32 arg0);

extern "C" void hModule__registerScriptClass(void) {
    hModule__registerNatives(hModule__ClassID_);
}

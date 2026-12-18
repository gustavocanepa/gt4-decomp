#include "types.h"

extern s32 hArrayElement__ClassID_;

extern "C" void hArrayElement__registerNatives(s32 arg0);

extern "C" void hArrayElement__registerScriptClass(void) {
    hArrayElement__registerNatives(hArrayElement__ClassID_);
}

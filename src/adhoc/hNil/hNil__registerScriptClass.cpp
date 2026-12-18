#include "types.h"

extern s32 hNil__ClassID_;

extern "C" void hNil__registerNatives(s32 arg0);

extern "C" void hNil__registerScriptClass(void) {
    hNil__registerNatives(hNil__ClassID_);
}

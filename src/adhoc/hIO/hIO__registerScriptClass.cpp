#include "types.h"

extern s32 hIO__ClassID_;

extern "C" void hIO__registerNatives(s32 arg0);

extern "C" void hIO__registerScriptClass(void) {
    hIO__registerNatives(hIO__ClassID_);
}

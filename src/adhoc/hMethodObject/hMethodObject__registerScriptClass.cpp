#include "types.h"

extern s32 hMethodObject__ClassID_;

extern "C" void hMethodObject__registerNatives(s32 arg0);

extern "C" void hMethodObject__registerScriptClass(void) {
    hMethodObject__registerNatives(hMethodObject__ClassID_);
}

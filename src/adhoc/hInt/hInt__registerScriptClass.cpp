#include "types.h"

extern s32 hInt__ClassID_;

extern "C" void hInt__registerNatives(s32 arg0);

extern "C" void hInt__registerScriptClass(void) {
    hInt__registerNatives(hInt__ClassID_);
}

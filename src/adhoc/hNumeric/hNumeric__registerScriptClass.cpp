#include "types.h"

extern s32 hNumeric__ClassID_;

extern "C" void hNumeric__registerNatives(s32 arg0);

extern "C" void hNumeric__registerScriptClass(void) {
    hNumeric__registerNatives(hNumeric__ClassID_);
}

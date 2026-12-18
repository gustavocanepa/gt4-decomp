#include "types.h"

extern s32 hFloat__ClassID_;

extern "C" void hFloat__registerNatives(s32 arg0);

extern "C" void hFloat__registerScriptClass(void) {
    hFloat__registerNatives(hFloat__ClassID_);
}

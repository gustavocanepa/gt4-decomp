#include "types.h"

extern s32 hArray__ClassID_;

extern "C" void hArray__registerNatives(s32 arg0);

extern "C" void hArray__registerScriptClass(void) {
    hArray__registerNatives(hArray__ClassID_);
}

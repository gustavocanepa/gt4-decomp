#include "types.h"

extern s32 hThreadGroup__ClassID_;

extern "C" void hThreadGroup__InitClass(s32 arg0);

extern "C" void hThreadGroup__registerScriptClass(void) {
    hThreadGroup__InitClass(hThreadGroup__ClassID_);
}

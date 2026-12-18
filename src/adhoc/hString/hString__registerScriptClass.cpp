#include "types.h"

extern s32 hString__ClassID_;

extern "C" void hString__InitClass(s32 arg0);

extern "C" void hString__registerScriptClass(void) {
    hString__InitClass(hString__ClassID_);
}

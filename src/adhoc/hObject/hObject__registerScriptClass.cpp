#include "types.h"

extern s32 hObject__ClassID_;

extern "C" void hObject__InitClass(s32 arg0);

extern "C" void hObject__registerScriptClass(void) {
    hObject__InitClass(hObject__ClassID_);
}

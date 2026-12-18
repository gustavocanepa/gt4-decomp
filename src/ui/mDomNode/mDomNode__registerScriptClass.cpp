#include "types.h"

extern s32 mDomNode__ClassID_;

extern "C" void mDomNode__InitClass(s32 arg0);

extern "C" void mDomNode__registerScriptClass(void) {
    mDomNode__InitClass(mDomNode__ClassID_);
}

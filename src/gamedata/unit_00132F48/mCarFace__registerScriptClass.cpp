#include "types.h"

extern s32 mCarFace__ClassID_;

extern "C" void mCarFace__InitClass(s32 arg0);

extern "C" void mCarFace__registerScriptClass(void) {
    mCarFace__InitClass(mCarFace__ClassID_);
}

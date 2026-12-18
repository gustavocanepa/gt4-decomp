#include "types.h"

extern s32 mTransform__ClassID_;

extern "C" void mTransform__InitClass(s32 arg0);

extern "C" void mTransform__registerScriptClass(void) {
    mTransform__InitClass(mTransform__ClassID_);
}

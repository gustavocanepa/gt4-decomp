#include "types.h"

extern s32 mTransition__ClassID_;

extern "C" void mTransition__InitClass(s32 arg0);

extern "C" void mTransition__registerScriptClass(void) {
    mTransition__InitClass(mTransition__ClassID_);
}

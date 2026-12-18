#include "types.h"

extern s32 mPresent__ClassID_;

extern "C" void mPresent__InitClass(s32 arg0);

extern "C" void mPresent__registerScriptClass(void) {
    mPresent__InitClass(mPresent__ClassID_);
}

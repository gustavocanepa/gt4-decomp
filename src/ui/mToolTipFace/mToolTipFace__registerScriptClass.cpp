#include "types.h"

extern s32 mToolTipFace__ClassID_;

extern "C" void mToolTipFace__registerNatives(s32 arg0);

extern "C" void mToolTipFace__registerScriptClass(void) {
    mToolTipFace__registerNatives(mToolTipFace__ClassID_);
}

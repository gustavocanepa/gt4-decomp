#include "types.h"

extern s32 mRenderContext__ClassID_;

extern "C" void mRenderContext__registerNatives(s32 arg0);

extern "C" void mRenderContext__registerScriptClass(void) {
    mRenderContext__registerNatives(mRenderContext__ClassID_);
}

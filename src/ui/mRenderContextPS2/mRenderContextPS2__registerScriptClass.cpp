#include "types.h"

extern s32 mRenderContextPS3__ClassID_;

extern "C" void mRenderContextPS2__registerNatives(s32 arg0);

extern "C" void mRenderContextPS2__registerScriptClass(void) {
    mRenderContextPS2__registerNatives(mRenderContextPS3__ClassID_);
}

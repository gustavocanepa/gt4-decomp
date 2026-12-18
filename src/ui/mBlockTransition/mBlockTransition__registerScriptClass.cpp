#include "types.h"

extern s32 mBlockTransition__ClassID_;

extern "C" void mBlockTransition__registerNatives(s32 arg0);

extern "C" void mBlockTransition__registerScriptClass(void) {
    mBlockTransition__registerNatives(mBlockTransition__ClassID_);
}

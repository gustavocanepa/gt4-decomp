#include "types.h"

extern s32 mInputNumberFace__ClassID_;

extern "C" void mInputNumberFace__registerNatives(s32 arg0);

extern "C" void mInputNumberFace__registerScriptClass(void) {
    mInputNumberFace__registerNatives(mInputNumberFace__ClassID_);
}

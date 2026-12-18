#include "types.h"

extern s32 mModelFace__ClassID_;

extern "C" void mModelFace__InitClass(s32 arg0);

extern "C" void mModelFace__registerScriptClass(void) {
    mModelFace__InitClass(mModelFace__ClassID_);
}

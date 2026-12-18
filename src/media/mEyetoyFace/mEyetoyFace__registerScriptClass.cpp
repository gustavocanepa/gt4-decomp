#include "types.h"

extern s32 mEyetoyFace__ClassID_;

extern "C" void mEyetoyFace__InitClass(s32 arg0);

extern "C" void mEyetoyFace__registerScriptClass(void) {
    mEyetoyFace__InitClass(mEyetoyFace__ClassID_);
}

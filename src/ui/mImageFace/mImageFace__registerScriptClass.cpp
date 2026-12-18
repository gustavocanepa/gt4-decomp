#include "types.h"

extern s32 mImageFace__ClassID_;

extern "C" void mImageFace__InitClass(s32 arg0);

extern "C" void mImageFace__registerScriptClass(void) {
    mImageFace__InitClass(mImageFace__ClassID_);
}

#include "types.h"

extern s32 mFrameImageFace__ClassID_;

extern "C" void mFrameImageFace__InitClass(s32 arg0);

extern "C" void mFrameImageFace__registerScriptClass(void) {
    mFrameImageFace__InitClass(mFrameImageFace__ClassID_);
}

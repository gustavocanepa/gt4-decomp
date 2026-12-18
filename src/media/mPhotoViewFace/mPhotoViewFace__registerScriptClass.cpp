#include "types.h"

extern s32 mPhotoViewFace__ClassID_;

extern "C" void mPhotoViewFace__registerNatives(s32 arg0);

extern "C" void mPhotoViewFace__registerScriptClass(void) {
    mPhotoViewFace__registerNatives(mPhotoViewFace__ClassID_);
}

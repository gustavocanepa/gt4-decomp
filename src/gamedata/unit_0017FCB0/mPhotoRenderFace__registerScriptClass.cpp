#include "types.h"

extern s32 mPhotoRenderFace__ClassID_;

extern "C" void mPhotoRenderFace__registerNatives(s32 arg0);

extern "C" void mPhotoRenderFace__registerScriptClass(void) {
    mPhotoRenderFace__registerNatives(mPhotoRenderFace__ClassID_);
}

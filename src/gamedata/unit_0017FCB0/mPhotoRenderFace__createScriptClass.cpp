#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mPhotoRenderFace__ClassID_;

extern "C" void mPhotoRenderFace__createScriptClass(void) {
    mPhotoRenderFace__ClassID_ = adhoc__createClassRecord();
}

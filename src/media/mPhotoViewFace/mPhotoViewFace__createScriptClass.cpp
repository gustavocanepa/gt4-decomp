#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mPhotoViewFace__ClassID_;

extern "C" void mPhotoViewFace__createScriptClass(void) {
    mPhotoViewFace__ClassID_ = adhoc__createClassRecord();
}

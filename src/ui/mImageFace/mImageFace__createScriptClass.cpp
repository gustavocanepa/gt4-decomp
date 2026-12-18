#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mImageFace__ClassID_;

extern "C" void mImageFace__createScriptClass(void) {
    mImageFace__ClassID_ = adhoc__createClassRecord();
}

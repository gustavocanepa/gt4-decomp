#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mFrameImageFace__ClassID_;

extern "C" void mFrameImageFace__createScriptClass(void) {
    mFrameImageFace__ClassID_ = adhoc__createClassRecord();
}

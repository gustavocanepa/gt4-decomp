#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mSlideShowFace__ClassID_;

extern "C" void mSlideShowFace__createScriptClass(void) {
    mSlideShowFace__ClassID_ = adhoc__createClassRecord();
}

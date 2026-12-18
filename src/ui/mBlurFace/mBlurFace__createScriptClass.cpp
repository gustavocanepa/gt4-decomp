#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mBlurFace__ClassID_;

extern "C" void mBlurFace__createScriptClass(void) {
    mBlurFace__ClassID_ = adhoc__createClassRecord();
}

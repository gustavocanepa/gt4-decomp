#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mColorFace__ClassID_;

extern "C" void mColorFace__createScriptClass(void) {
    mColorFace__ClassID_ = adhoc__createClassRecord();
}

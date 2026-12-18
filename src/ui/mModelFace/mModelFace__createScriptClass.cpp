#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mModelFace__ClassID_;

extern "C" void mModelFace__createScriptClass(void) {
    mModelFace__ClassID_ = adhoc__createClassRecord();
}

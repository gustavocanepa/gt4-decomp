#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mTextFace__ClassID_;

extern "C" void mTextFace__createScriptClass(void) {
    mTextFace__ClassID_ = adhoc__createClassRecord();
}

#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mEyetoyImageProcessor__ClassID_;

extern "C" void mEyetoyImageProcessor__createScriptClass(void) {
    mEyetoyImageProcessor__ClassID_ = adhoc__createClassRecord();
}

#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mPresent__ClassID_;

extern "C" void mPresent__createScriptClass(void) {
    mPresent__ClassID_ = adhoc__createClassRecord();
}

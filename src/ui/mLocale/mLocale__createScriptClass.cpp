#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mLocale__ClassID_;

extern "C" void mLocale__createScriptClass(void) {
    mLocale__ClassID_ = adhoc__createClassRecord();
}

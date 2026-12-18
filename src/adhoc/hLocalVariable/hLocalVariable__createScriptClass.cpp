#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hLocalVariable__ClassID_;

extern "C" void hLocalVariable__createScriptClass(void) {
    hLocalVariable__ClassID_ = adhoc__createClassRecord();
}

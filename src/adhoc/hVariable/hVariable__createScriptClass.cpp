#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hVariable__ClassID_;

extern "C" void hVariable__createScriptClass(void) {
    hVariable__ClassID_ = adhoc__createClassRecord();
}

#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hModuleVariable__ClassID_;

extern "C" void hModuleVariable__createScriptClass(void) {
    hModuleVariable__ClassID_ = adhoc__createClassRecord();
}

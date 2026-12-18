#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hFunctionObject__ClassID_;

extern "C" void hFunctionObject__createScriptClass(void) {
    hFunctionObject__ClassID_ = adhoc__createClassRecord();
}

#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hNil__ClassID_;

extern "C" void hNil__createScriptClass(void) {
    hNil__ClassID_ = adhoc__createClassRecord();
}

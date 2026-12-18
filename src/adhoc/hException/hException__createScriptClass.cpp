#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hException__ClassID_;

extern "C" void hException__createScriptClass(void) {
    hException__ClassID_ = adhoc__createClassRecord();
}

#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hArrayElement__ClassID_;

extern "C" void hArrayElement__createScriptClass(void) {
    hArrayElement__ClassID_ = adhoc__createClassRecord();
}

#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hModule__ClassID_;

extern "C" void hModule__createScriptClass(void) {
    hModule__ClassID_ = adhoc__createClassRecord();
}

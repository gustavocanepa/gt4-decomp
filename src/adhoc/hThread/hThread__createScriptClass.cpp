#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hThread__ClassID_;

extern "C" void hThread__createScriptClass(void) {
    hThread__ClassID_ = adhoc__createClassRecord();
}

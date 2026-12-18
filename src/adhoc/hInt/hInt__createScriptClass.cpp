#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hInt__ClassID_;

extern "C" void hInt__createScriptClass(void) {
    hInt__ClassID_ = adhoc__createClassRecord();
}

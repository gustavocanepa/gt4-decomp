#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hIO__ClassID_;

extern "C" void hIO__createScriptClass(void) {
    hIO__ClassID_ = adhoc__createClassRecord();
}

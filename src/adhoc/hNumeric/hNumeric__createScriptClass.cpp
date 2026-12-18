#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hNumeric__ClassID_;

extern "C" void hNumeric__createScriptClass(void) {
    hNumeric__ClassID_ = adhoc__createClassRecord();
}

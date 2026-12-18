#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hString__ClassID_;

extern "C" void hString__createScriptClass(void) {
    hString__ClassID_ = adhoc__createClassRecord();
}

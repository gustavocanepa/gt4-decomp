#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hArray__ClassID_;

extern "C" void hArray__createScriptClass(void) {
    hArray__ClassID_ = adhoc__createClassRecord();
}

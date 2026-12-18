#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hMethodObject__ClassID_;

extern "C" void hMethodObject__createScriptClass(void) {
    hMethodObject__ClassID_ = adhoc__createClassRecord();
}

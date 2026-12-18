#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hThreadGroup__ClassID_;

extern "C" void hThreadGroup__createScriptClass(void) {
    hThreadGroup__ClassID_ = adhoc__createClassRecord();
}

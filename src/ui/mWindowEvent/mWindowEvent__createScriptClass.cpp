#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mWindowEvent__ClassID_;

extern "C" void mWindowEvent__createScriptClass(void) {
    mWindowEvent__ClassID_ = adhoc__createClassRecord();
}

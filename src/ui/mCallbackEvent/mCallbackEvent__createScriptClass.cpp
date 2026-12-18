#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mCallbackEvent__ClassID_;

extern "C" void mCallbackEvent__createScriptClass(void) {
    mCallbackEvent__ClassID_ = adhoc__createClassRecord();
}

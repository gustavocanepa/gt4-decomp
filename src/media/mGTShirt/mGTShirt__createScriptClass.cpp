#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mGTShirt__ClassID_;

extern "C" void mGTShirt__createScriptClass(void) {
    mGTShirt__ClassID_ = adhoc__createClassRecord();
}

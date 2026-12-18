#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mSystem__ClassID_;

extern "C" void mSystem__createScriptClass(void) {
    mSystem__ClassID_ = adhoc__createClassRecord();
}

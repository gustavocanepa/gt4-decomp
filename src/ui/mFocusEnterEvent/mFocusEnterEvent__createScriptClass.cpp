#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mFocusEnterEvent__ClassID_;

extern "C" void mFocusEnterEvent__createScriptClass(void) {
    mFocusEnterEvent__ClassID_ = adhoc__createClassRecord();
}

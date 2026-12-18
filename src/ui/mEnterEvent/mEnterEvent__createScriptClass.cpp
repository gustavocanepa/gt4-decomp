#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mEnterEvent__ClassID_;

extern "C" void mEnterEvent__createScriptClass(void) {
    mEnterEvent__ClassID_ = adhoc__createClassRecord();
}

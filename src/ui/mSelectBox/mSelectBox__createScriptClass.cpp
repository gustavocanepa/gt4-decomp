#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mSelectBox__ClassID_;

extern "C" void mSelectBox__createScriptClass(void) {
    mSelectBox__ClassID_ = adhoc__createClassRecord();
}

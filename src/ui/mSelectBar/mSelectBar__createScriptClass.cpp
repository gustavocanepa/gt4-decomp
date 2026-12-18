#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mSelectBar__ClassID_;

extern "C" void mSelectBar__createScriptClass(void) {
    mSelectBar__ClassID_ = adhoc__createClassRecord();
}

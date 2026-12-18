#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mWidget__ClassID_;

extern "C" void mWidget__createScriptClass(void) {
    mWidget__ClassID_ = adhoc__createClassRecord();
}

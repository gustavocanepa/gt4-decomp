#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mKeytopBox__ClassID_;

extern "C" void mKeytopBox__createScriptClass(void) {
    mKeytopBox__ClassID_ = adhoc__createClassRecord();
}

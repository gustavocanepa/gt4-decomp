#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mUpdateContextPS3__ClassID_;

extern "C" void mUpdateContextPS2__createScriptClass(void) {
    mUpdateContextPS3__ClassID_ = adhoc__createClassRecord();
}

#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mGameInputData__ClassID_;

extern "C" void mGameInputData__createScriptClass(void) {
    mGameInputData__ClassID_ = adhoc__createClassRecord();
}

#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mGameInputButton__ClassID_;

extern "C" void mGameInputButton__createScriptClass(void) {
    mGameInputButton__ClassID_ = adhoc__createClassRecord();
}

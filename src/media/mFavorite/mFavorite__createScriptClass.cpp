#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mFavorite__ClassID_;

extern "C" void mFavorite__createScriptClass(void) {
    mFavorite__ClassID_ = adhoc__createClassRecord();
}

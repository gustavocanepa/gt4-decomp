#include "types.h"

extern s32 mFavorite__ClassID_;

extern "C" void mFavorite__InitClass(s32 arg0);

extern "C" void mFavorite__registerScriptClass(void) {
    mFavorite__InitClass(mFavorite__ClassID_);
}

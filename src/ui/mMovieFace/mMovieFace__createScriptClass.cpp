#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mMovieFace__ClassID_;

extern "C" void mMovieFace__createScriptClass(void) {
    mMovieFace__ClassID_ = adhoc__createClassRecord();
}

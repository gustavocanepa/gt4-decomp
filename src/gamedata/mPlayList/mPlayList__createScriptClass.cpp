#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mPlayList__ClassID_;

extern "C" void mPlayList__createScriptClass(void) {
    mPlayList__ClassID_ = adhoc__createClassRecord();
}

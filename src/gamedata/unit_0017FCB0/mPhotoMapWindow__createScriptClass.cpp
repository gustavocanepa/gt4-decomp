#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mPhotoMapWindow__ClassID_;

extern "C" void mPhotoMapWindow__createScriptClass(void) {
    mPhotoMapWindow__ClassID_ = adhoc__createClassRecord();
}

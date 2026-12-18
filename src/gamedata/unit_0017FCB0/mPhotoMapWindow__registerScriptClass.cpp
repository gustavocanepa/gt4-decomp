#include "types.h"

extern s32 mPhotoMapWindow__ClassID_;

extern "C" void mPhotoMapWindow__registerNatives(s32 arg0);

extern "C" void mPhotoMapWindow__registerScriptClass(void) {
    mPhotoMapWindow__registerNatives(mPhotoMapWindow__ClassID_);
}

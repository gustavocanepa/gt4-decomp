#include "types.h"

extern s32 mPlayList__ClassID_;

extern "C" void mPlayList__InitClass(s32 arg0);

extern "C" void mPlayList__registerScriptClass(void) {
    mPlayList__InitClass(mPlayList__ClassID_);
}

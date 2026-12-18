#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mModelStream__ClassID_;

extern "C" void mModelStream__createScriptClass(void) {
    mModelStream__ClassID_ = adhoc__createClassRecord();
}

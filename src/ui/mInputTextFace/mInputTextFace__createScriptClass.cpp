#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mInputTextFace__ClassID_;

extern "C" void mInputTextFace__createScriptClass(void) {
    mInputTextFace__ClassID_ = adhoc__createClassRecord();
}

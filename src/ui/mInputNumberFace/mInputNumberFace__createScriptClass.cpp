#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mInputNumberFace__ClassID_;

extern "C" void mInputNumberFace__createScriptClass(void) {
    mInputNumberFace__ClassID_ = adhoc__createClassRecord();
}

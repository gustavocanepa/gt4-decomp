#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mDomNode__ClassID_;

extern "C" void mDomNode__createScriptClass(void) {
    mDomNode__ClassID_ = adhoc__createClassRecord();
}

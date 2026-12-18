#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mDomNodeList__ClassID_;

extern "C" void mDomNodeList__createScriptClass(void) {
    mDomNodeList__ClassID_ = adhoc__createClassRecord();
}

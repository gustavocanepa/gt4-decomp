#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mXml__ClassID_;

extern "C" void mXml__createScriptClass(void) {
    mXml__ClassID_ = adhoc__createClassRecord();
}

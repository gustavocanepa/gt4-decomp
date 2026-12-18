#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mBlob__ClassID_;

extern "C" void mBlob__createScriptClass(void) {
    mBlob__ClassID_ = adhoc__createClassRecord();
}

#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mCarFace__ClassID_;

extern "C" void mCarFace__createScriptClass(void) {
    mCarFace__ClassID_ = adhoc__createClassRecord();
}

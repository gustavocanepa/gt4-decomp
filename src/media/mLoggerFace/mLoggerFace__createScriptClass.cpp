#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mLoggerFace__ClassID_;

extern "C" void mLoggerFace__createScriptClass(void) {
    mLoggerFace__ClassID_ = adhoc__createClassRecord();
}

#include "types.h"

extern s32 mLoggerFace__ClassID_;

extern "C" void mLoggerFace__InitClass(s32 arg0);

extern "C" void mLoggerFace__registerScriptClass(void) {
    mLoggerFace__InitClass(mLoggerFace__ClassID_);
}

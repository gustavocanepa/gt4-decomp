#include "types.h"

extern s32 mXml__ClassID_;

extern "C" void mXml__registerNatives(s32 arg0);

extern "C" void mXml__registerScriptClass(void) {
    mXml__registerNatives(mXml__ClassID_);
}

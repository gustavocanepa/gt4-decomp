#include "types.h"

extern s32 hFileIO__ClassID_;

extern "C" void hFileIO__registerNatives(s32 arg0);

extern "C" void hFileIO__registerScriptClass(void) {
    hFileIO__registerNatives(hFileIO__ClassID_);
}

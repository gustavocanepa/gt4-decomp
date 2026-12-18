#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hFileIO__ClassID_;

extern "C" void hFileIO__createScriptClass(void) {
    hFileIO__ClassID_ = adhoc__createClassRecord();
}

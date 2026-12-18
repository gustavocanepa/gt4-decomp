#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hCode__ClassID_;

extern "C" void hCode__createScriptClass(void) {
    hCode__ClassID_ = adhoc__createClassRecord();
}

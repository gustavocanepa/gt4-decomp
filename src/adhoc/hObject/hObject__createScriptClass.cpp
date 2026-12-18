#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hObject__ClassID_;

extern "C" void hObject__createScriptClass(void) {
    hObject__ClassID_ = adhoc__createClassRecord();
}

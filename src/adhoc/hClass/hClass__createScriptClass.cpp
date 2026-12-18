#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 hClass__ClassID_;

extern "C" void hClass__createScriptClass(void) {
    hClass__ClassID_ = adhoc__createClassRecord();
}

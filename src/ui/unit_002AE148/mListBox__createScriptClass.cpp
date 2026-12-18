#include "types.h"

extern "C" s32 adhoc__createClassRecord(void);
extern s32 mListBox__ClassID_;

extern "C" void mListBox__createScriptClass(void) {
    mListBox__ClassID_ = adhoc__createClassRecord();
}

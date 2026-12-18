#include "types.h"

extern s32 mListBox__ClassID_;

extern "C" void mListBox__registerNatives(s32 arg0);

extern "C" void mListBox__registerScriptClass(void) {
    mListBox__registerNatives(mListBox__ClassID_);
}

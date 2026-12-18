#include "types.h"

extern "C" void mListBoxHandle__destroy(void *arg0, int arg1);
extern "C" void mListBox__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 mListBox__get_total_item_count(char *arg0);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MListBox__getItemCount(s32 *arg0, void *arg1, s32 arg2) {
    char *h[4];
    if (arg2 == 0) {
        s32 buf[4];
        s32 *buf0;
        s32 newVal;
        s32 oldVal;
        s32 v;
        mListBox__initHandleFromCast(h, arg1);
        v = mListBox__get_total_item_count(h[0]);
        buf0 = buf;
        adhoc__boxInt(buf0, v);
        if (arg0 != buf0) {
            newVal = buf0[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(buf0, 2);
        mListBoxHandle__destroy(h, 2);
    }
}

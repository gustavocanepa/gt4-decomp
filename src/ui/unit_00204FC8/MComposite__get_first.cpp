#include "types.h"

extern "C" void mCompositeHandle__destroy(void *arg0, int arg1);
extern "C" void mComposite__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 ui__readWordAt0xA4_00206868(s32 arg0);
extern "C" void RefHandle__initRetained_00309348(s32 *arg0, s32 *arg1);
extern "C" void RefHandle__destroy_00309378(s32 *arg0, int arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MComposite__get_first(s32 *arg0, void *arg1) {
    s32 buf1[4];
    s32 buf0[4];
    s32 temp;
    s32 newVal;
    s32 oldVal;

    mComposite__initHandleFromCast(buf1, arg1);
    s32 *ptemp = &temp;
    temp = ui__readWordAt0xA4_00206868(buf1[0]);
    s32 *p0 = buf0;
    RefHandle__initRetained_00309348(p0, ptemp);
    if (arg0 != p0) {
        newVal = *p0;
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    RefHandle__destroy_00309378(p0, 2);
    mCompositeHandle__destroy(buf1, 2);
}

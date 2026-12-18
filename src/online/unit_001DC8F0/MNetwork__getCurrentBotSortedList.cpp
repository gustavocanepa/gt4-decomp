#include "types.h"

extern "C" void mNetwork__initHandleFromCast(s32 *arg0);
extern "C" void func_001F8060(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void hArrayHandle__destroy(s32 *arg0, s32 arg1);
extern "C" void mNetworkHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MNetwork__getCurrentBotSortedList(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p1 = buf1;
    s32 newVal;
    s32 oldVal;

    mNetwork__initHandleFromCast(p1);
    func_001F8060(buf0, *p1);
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
    hArrayHandle__destroy(buf0, 2);
    mNetworkHandle__destroy(p1, 2);
}

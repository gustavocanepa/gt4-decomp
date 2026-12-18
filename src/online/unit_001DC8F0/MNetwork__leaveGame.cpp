#include "types.h"

struct RefCounter {
    s32 ref;
};

extern "C" void mNetwork__initHandleFromCast(void *arg0, void *arg1);
extern "C" void *func_001F4E18(void *arg0);
extern "C" void *func_001F4E68(void *arg0);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void mNetworkHandle__destroy(void *arg0, int arg1);

extern "C" void MNetwork__leaveGame(s32 *arg0, void *arg1, s32 arg2) {
    void *h[4];
    s32 buf0[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    mNetwork__initHandleFromCast(h, arg1);
    if (((arg2 == 0) && (func_001F4E18(h[0]) == 0)) || (func_001F4E68(h[0]) == 0)) {
        p_s2 = buf0;
        adhoc__boxInt(p_s2, 0);
        if (arg0 != p_s2) {
            newVal = *p_s2;
            if (newVal != 0) {
                RefCounter__retain((RefCounter *)newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release((RefCounter *)oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(p_s2, 2);
        mNetworkHandle__destroy(h, 2);
    } else {
        p_s2 = buf0;
        adhoc__boxInt(p_s2, 1);
        if (arg0 != p_s2) {
            newVal = *p_s2;
            if (newVal != 0) {
                RefCounter__retain((RefCounter *)newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release((RefCounter *)oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(p_s2, 2);
        mNetworkHandle__destroy(h, 2);
    }
}

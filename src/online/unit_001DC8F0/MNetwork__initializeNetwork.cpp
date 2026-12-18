#include "types.h"
extern "C" void mNetworkHandle__destroy(void *, int) throw();
extern "C" void mNetwork__initHandleFromCast(void *, void *) throw();
extern "C" s32 func_001F0E98(s32, s32);
extern "C" s32 func_001F0FC8(s32, s32);
extern "C" void mNetConfHandle__destroy(void *, int);
extern "C" void mNetConf__initHandleFromCast(void *, void *);
extern "C" void HInt__dtor(void *, int);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

extern "C" void MNetwork__initializeNetwork(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf0[4];
    s32 bufx[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 res;
    s32 newVal;
    s32 oldVal;
    res = 0;
    if (arg2 == 1) {
        mNetwork__initHandleFromCast(buf0, arg1);
        s32 *p_s0 = buf2;
        s32 s1 = buf0[0];
        mNetConf__initHandleFromCast(p_s0, arg3);
        res = func_001F0E98(s1, *p_s0 + 0x10);
        mNetConfHandle__destroy(p_s0, 2);
        mNetworkHandle__destroy(buf0, 2);
    } else if (arg2 >= 2) {
        hInt__initHandleFromCast(buf0, arg3);
        s32 *p_s0 = buf3;
        mNetwork__initHandleFromCast(p_s0, arg1);
        s32 s1 = *p_s0;
        res = func_001F0FC8(s1, adhoc__readWordAt0x10_002FE250(buf0[0]));
        mNetworkHandle__destroy(p_s0, 2);
        HInt__dtor(buf0, 2);
    }
    adhoc__boxInt(buf0, res);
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
}

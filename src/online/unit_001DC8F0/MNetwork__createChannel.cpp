#include "types.h"
extern "C" void mNetworkHandle__destroy(void *, int) throw();
extern "C" void mNetwork__initHandleFromCast(void *, void *) throw();
extern "C" s32 func_001F2A98(s32, s32, s32, s32);
extern "C" void HInt__dtor(void *, int);
extern "C" s32 hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__add0x10ToInput_00314920(s32);
extern "C" s32 func_00314AD8(s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

extern "C" void MNetwork__createChannel(s32 *arg0, void *arg1, s32 arg2, char *arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 *p_s5;
    s32 *p_s4;
    s32 *p_s2;
    s32 s0;
    s32 s1;
    s32 s6;
    s32 newVal;
    s32 oldVal;
    if (arg2 >= 2) {
        s6 = 0;
        mNetwork__initHandleFromCast(buf0, arg1);
        p_s5 = buf1;
        hString__initHandleFromCast(p_s5, arg3);
        p_s4 = buf2;
        hInt__initHandleFromCast(p_s4, arg3 + 4);
        if (arg2 >= 3) {
            p_s2 = buf3;
            hString__initHandleFromCast(p_s2, arg3 + 8);
            s6 = func_00314AD8(*p_s2);
            hStringHandle__destroy(p_s2, 2);
        } else {
            p_s2 = buf3;
        }
        s1 = buf0[0];
        s0 = adhoc__add0x10ToInput_00314920(*p_s5);
        adhoc__boxInt(p_s2, func_001F2A98(s1, s0, s6, adhoc__readWordAt0x10_002FE250(*p_s4)) != 0);
        if (arg0 != p_s2) {
            newVal = *p_s2;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(p_s2, 2);
        HInt__dtor(p_s4, 2);
        hStringHandle__destroy(p_s5, 2);
        mNetworkHandle__destroy(buf0, 2);
    }
}

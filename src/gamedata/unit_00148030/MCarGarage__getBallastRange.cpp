#include "types.h"

extern "C" void mCarGarage__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mCarGarageHandle__destroy(void *arg0, s32 arg1);
extern "C" void hArray__allocateHandle_002EFC48(void *arg0, s32 arg1);
extern "C" s32 *HArray__operator_index(void *h, s32 arg);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void HInt__dtor(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);
extern "C" void hArrayHandle__destroy(void *arg0, s32 arg1);

extern "C" void MCarGarage__getBallastRange(s32 *arg0, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 *s1;
    s32 newVal;
    s32 oldVal;

    mCarGarage__initHandleFromCast(buf0, arg1);
    mCarGarageHandle__destroy(buf0, 2);
    hArray__allocateHandle_002EFC48(buf0, 4);
    s1 = HArray__operator_index(buf0, 0);
    p_s2 = buf1;
    adhoc__boxInt(p_s2, 0);
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);

    s1 = HArray__operator_index(buf0, 1);
    adhoc__boxInt(p_s2, 0xC8);
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);

    s1 = HArray__operator_index(buf0, 2);
    adhoc__boxInt(p_s2, -0x32);
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);

    s1 = HArray__operator_index(buf0, 3);
    adhoc__boxInt(p_s2, 0x32);
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);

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
}

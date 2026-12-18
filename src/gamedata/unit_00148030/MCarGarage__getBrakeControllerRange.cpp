#include "types.h"

extern "C" void func_0013BDC0(void *arg0, void *arg1);
extern "C" void func_0013BD68(void *arg0, s32 arg1);
extern "C" void func_002EFC48(void *arg0, s32 arg1);
extern "C" s32 *HArray__operator_index(void *h, s32 arg);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void HInt__dtor(void *arg0, s32 arg1);
extern "C" void func_002ED5C0(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);

extern "C" void MCarGarage__getBrakeControllerRange(s32 *arg0, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    u8 *s3;
    s32 *p_s2;
    s32 *s1;
    s32 newVal;
    s32 oldVal;

    func_0013BDC0(buf0, arg1);
    s3 = (u8 *)buf0[0] + 0x30;
    func_0013BD68(buf0, 2);
    func_002EFC48(buf0, 6);

    s1 = HArray__operator_index(buf0, 0);
    p_s2 = buf1;
    adhoc__boxInt(p_s2, s3[3]);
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
    adhoc__boxInt(p_s2, s3[4]);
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
    adhoc__boxInt(p_s2, s3[5]);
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
    adhoc__boxInt(p_s2, s3[7]);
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

    s1 = HArray__operator_index(buf0, 4);
    adhoc__boxInt(p_s2, s3[8]);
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

    s1 = HArray__operator_index(buf0, 5);
    adhoc__boxInt(p_s2, s3[9]);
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
    func_002ED5C0(buf0, 2);
}

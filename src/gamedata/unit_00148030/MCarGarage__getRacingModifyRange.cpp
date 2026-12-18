#include "types.h"

extern "C" s32 mCarGarage__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mCarGarageHandle__destroy(void *arg0, s32 arg1);
extern "C" void hArray__allocateHandle_002EFC48(void *arg0, s32 arg1);
extern "C" s32 gamedata__readWordAt0x14_00147D80(void *arg0);
extern "C" s64 func_00440AF0(void *arg0);
extern "C" s32 *HArray__operator_index(void *h, s32 arg);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void HInt__dtor(void *arg0, s32 arg1);
extern "C" void hArrayHandle__destroy(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);

extern "C" void MCarGarage__getRacingModifyRange(s32 *arg0, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 *s1;
    u8 *s3;
    s64 s0;
    u8 s5 = 0;
    u8 s6 = 0;
    s32 newVal;
    s32 oldVal;

    mCarGarage__initHandleFromCast(buf0, arg1);
    s3 = (u8 *)buf0[0] + 0x30;
    mCarGarageHandle__destroy(buf0, 2);
    hArray__allocateHandle_002EFC48(buf0, 4);
    p_s2 = buf1;
    mCarGarage__initHandleFromCast(p_s2, arg1);
    s0 = func_00440AF0((void *)gamedata__readWordAt0x14_00147D80((void *)p_s2[0]));
    mCarGarageHandle__destroy(p_s2, 2);
    if (s0 != -1) {
        s5 = s3[0x137];
        s6 = s3[0x138];
    }

    s1 = HArray__operator_index(buf0, 0);
    adhoc__boxInt(p_s2, s3[0x5D] + s5);
    if (s1 != p_s2) {
        newVal = p_s2[0];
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
    adhoc__boxInt(p_s2, s3[0x5E] + s6);
    if (s1 != p_s2) {
        newVal = p_s2[0];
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
    adhoc__boxInt(p_s2, s3[0x60] + s5);
    if (s1 != p_s2) {
        newVal = p_s2[0];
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
    adhoc__boxInt(p_s2, s3[0x61] + s6);
    if (s1 != p_s2) {
        newVal = p_s2[0];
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

#include "types.h"

struct RefCounter;

extern "C" void mCarGarage__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mCarGarageHandle__destroy(void *arg0, s32 arg1);
extern "C" void hArray__allocateHandle_002EFC48(void *arg0, s32 arg1);
extern "C" s32 *HArray__operator_index(void *h, s32 arg);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void HInt__dtor(void *arg0, s32 arg1);
extern "C" void hArrayHandle__destroy(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void MCarGarage__getASCCRange(s32 *arg0, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 *s1;
    u8 *s3;
    s32 newVal;
    s32 oldVal;

    mCarGarage__initHandleFromCast(buf0, arg1);
    s3 = (u8 *)buf0[0] + 0x30;
    mCarGarageHandle__destroy(buf0, 2);
    hArray__allocateHandle_002EFC48(buf0, 0xC);
    s1 = HArray__operator_index(buf0, 0);
    p_s2 = buf1;
    adhoc__boxInt(p_s2, (void *)(s32)s3[0x11E]);
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);

    s1 = HArray__operator_index(buf0, 1);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0x11F]);
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);

    s1 = HArray__operator_index(buf0, 2);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0x120]);
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);

    s1 = HArray__operator_index(buf0, 3);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0x124]);
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);

    s1 = HArray__operator_index(buf0, 4);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0x125]);
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);

    s1 = HArray__operator_index(buf0, 5);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0x126]);
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);

    s1 = HArray__operator_index(buf0, 6);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0x129]);
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);

    s1 = HArray__operator_index(buf0, 7);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0x12A]);
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);

    s1 = HArray__operator_index(buf0, 8);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0x12B]);
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);

    s1 = HArray__operator_index(buf0, 9);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0x12F]);
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);

    s1 = HArray__operator_index(buf0, 0xA);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0x130]);
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);

    s1 = HArray__operator_index(buf0, 0xB);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0x131]);
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *s1;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);

    if (arg0 != buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *arg0 = newVal;
    }
    hArrayHandle__destroy(buf0, 2);
}

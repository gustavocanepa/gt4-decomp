/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned char u8;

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

extern "C" void MCarGarage__getSuspensionRange(s32 *arg0, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    u8 *s3;
    s32 newVal;
    s32 oldVal;

    mCarGarage__initHandleFromCast(buf0, arg1);
    s3 = (u8 *)buf0[0] + 0x30;
    mCarGarageHandle__destroy(buf0, 2);
    hArray__allocateHandle_002EFC48(buf0, 0x2A);
    {
    s32 *s1 = HArray__operator_index(buf0, 0);
    p_s2 = buf1;
    adhoc__boxInt(p_s2, (void *)(s32)*(unsigned short *)(s3 + 0x84));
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 1);
    adhoc__boxInt(p_s2, (void *)(s32)*(unsigned short *)(s3 + 0x86));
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 2);
    adhoc__boxInt(p_s2, (void *)(s32)*(unsigned short *)(s3 + 0x8A));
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 3);
    adhoc__boxInt(p_s2, (void *)(s32)*(unsigned short *)(s3 + 0x8C));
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 4);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0x93]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 5);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0x94]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 6);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0x96]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 7);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0x97]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 8);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xAB]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 9);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xAC]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 10);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xAE]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 11);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xAF]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 12);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xB8]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 13);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xB9]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 14);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xBB]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 15);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xBC]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 16);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xCC]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 17);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xCD]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 18);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xCE]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 19);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xD0]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 20);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xD1]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 21);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xD3]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 22);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xD4]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 23);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xD5]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 24);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xD7]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 25);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xD8]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 26);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xDA]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 27);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xDB]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 28);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xDC]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 29);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xDE]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 30);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xDF]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 31);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xE1]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 32);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xE2]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 33);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xE3]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 34);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xE5]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 35);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xE6]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 36);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xEA]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 37);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xEB]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 38);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xEC]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 39);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xEE]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 40);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xEF]);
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
    }

    {
    s32 *s1 = HArray__operator_index(buf0, 41);
    adhoc__boxInt(p_s2, (void *)(s32)s3[0xF0]);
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
    }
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

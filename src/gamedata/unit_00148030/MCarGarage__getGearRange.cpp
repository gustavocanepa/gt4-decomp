/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef unsigned char u8;

struct RefCounter;

extern "C" void *mCarGarage__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mCarGarageHandle__destroy(void *arg0, s32 arg1);
extern "C" void hArray__allocateHandle_002EFC48(void *arg0, s32 arg1);
extern "C" s32 *HArray__operator_index(void *h, s32 arg);
extern "C" void adhoc__boxInt(void *arg0, void *arg1);
extern "C" void HInt__dtor(void *arg0, s32 arg1);
extern "C" void hArrayHandle__destroy(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);


struct VEntry { short delta, index; int (*fn)(void *); };
struct VObj { int pad; VEntry *vtbl; };
extern "C" void *gamedata__readWordAt0x14_00147D80(void *);
extern "C" void *race__passWordAt0x490AsSecondArg_00441248(void *);
extern "C" void func_004413C8(void *, void *);
extern "C" int func_00445780(void *);
extern "C" unsigned char race__readU8At0x132ByIndexAt0x490(void *);
extern "C" unsigned short func_0043EBE0(void *);
extern "C" void func_003553A0(void *, int, short, short *, short *);
extern "C" void *func_005A48D8(void *, int, unsigned);
extern "C" void MCarGarage__getGearRange(s32 *arg0, void *arg1, int arg2, VObj **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    short lo[16];
    short hi[16];
    char data[0x600];
    s32 *p_s2;
    u8 *s3;
    s32 newVal, oldVal;
    mCarGarage__initHandleFromCast(buf0, arg1);
    s3 = (u8 *)buf0[0] + 0x30;
    mCarGarageHandle__destroy(buf0, 2);
    hArray__allocateHandle_002EFC48(buf0, 23);
    {
    s32 *s1 = HArray__operator_index(buf0, 0);
    p_s2 = buf1;
    adhoc__boxInt(p_s2, (void *)(s32)(*(unsigned short *)(s3+0x24)));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 1);
    adhoc__boxInt(p_s2, (void *)(s32)(*(unsigned short *)(s3+0x26)));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 2);
    adhoc__boxInt(p_s2, (void *)(s32)(s3[0x32]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 3);
    adhoc__boxInt(p_s2, (void *)(s32)(s3[0x33]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    mCarGarage__initHandleFromCast(p_s2, arg1);
    void *ctx = gamedata__readWordAt0x14_00147D80((void *)*p_s2);
    mCarGarageHandle__destroy(p_s2, 2);
    func_004413C8(race__passWordAt0x490AsSecondArg_00441248(ctx), data);
    int gear = func_00445780(race__passWordAt0x490AsSecondArg_00441248(ctx));
    if (s3[0x32] < s3[0x33]) {
        if (arg2 > 0) {
            VObj *o = arg3[0];
            VEntry *e = &o->vtbl[11];
            data[0x156] = e->fn((char *)o + e->delta);
        }
        int n = race__readU8At0x132ByIndexAt0x490(ctx) * 10;
        short x = func_0043EBE0(ctx);
        func_003553A0(data, n, x, lo, hi);
    } else {
        func_005A48D8(lo, 0, 32);
        func_005A48D8(hi, 0, 32);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 4);
    adhoc__boxInt(p_s2, (void *)(s32)(gear));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 5);
    adhoc__boxInt(p_s2, (void *)(s32)(lo[gear]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 6);
    adhoc__boxInt(p_s2, (void *)(s32)(hi[1]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 7);
    adhoc__boxInt(p_s2, (void *)(s32)(lo[0]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 8);
    adhoc__boxInt(p_s2, (void *)(s32)(hi[0]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 9);
    adhoc__boxInt(p_s2, (void *)(s32)(lo[1]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 10);
    adhoc__boxInt(p_s2, (void *)(s32)(hi[1]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 11);
    adhoc__boxInt(p_s2, (void *)(s32)(lo[2]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 12);
    adhoc__boxInt(p_s2, (void *)(s32)(hi[2]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 13);
    adhoc__boxInt(p_s2, (void *)(s32)(lo[3]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 14);
    adhoc__boxInt(p_s2, (void *)(s32)(hi[3]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 15);
    adhoc__boxInt(p_s2, (void *)(s32)(lo[4]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 16);
    adhoc__boxInt(p_s2, (void *)(s32)(hi[4]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 17);
    adhoc__boxInt(p_s2, (void *)(s32)(lo[5]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 18);
    adhoc__boxInt(p_s2, (void *)(s32)(hi[5]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 19);
    adhoc__boxInt(p_s2, (void *)(s32)(lo[6]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 20);
    adhoc__boxInt(p_s2, (void *)(s32)(hi[6]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 21);
    adhoc__boxInt(p_s2, (void *)(s32)(lo[7]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
        *s1 = newVal;
    }
    HInt__dtor(p_s2, 2);
    }
    {
    s32 *s1 = HArray__operator_index(buf0, 22);
    adhoc__boxInt(p_s2, (void *)(s32)(hi[7]));
    if (s1 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) RefCounter__retain((RefCounter *)newVal);
        oldVal = *s1;
        if (oldVal != 0) RefCounter__release((RefCounter *)oldVal);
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

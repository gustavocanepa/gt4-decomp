#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

extern Rep D_00659FA8;
extern "C" void mCarGarage__initHandleFromCast(void *);
extern "C" s32 gamedata__readWordAt0x14_00147D80(s32);
extern "C" s32 race__passWordAt0x490AsSecondArg_00441248(s32);
extern "C" s32 SPEC_DATABASE__CarEquipments__getVariationOrder(s32);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void func_00445A50(s32, s32);
extern "C" s32 func_00145E00(s32, s32);
extern "C" char * func_005C2560(Rep *);
extern "C" s32 func_0057F260(s32);
extern "C" void func_005C2630(void *, s32, s32, s32, s32);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void mCarGarageHandle__destroy(void *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MCarGarage__getColorName(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    Str s2;
    s32 v_s2;
    s32 t1;
    s32 v_s1;
    s32 *p_s4;
    Str *p_s1;
    s32 v_s0;
    s32 newVal;
    s32 oldVal;
    mCarGarage__initHandleFromCast(buf0);
    v_s2 = race__passWordAt0x490AsSecondArg_00441248(gamedata__readWordAt0x14_00147D80(buf0[0]));
    t1 = SPEC_DATABASE__CarEquipments__getVariationOrder(v_s2);
    v_s1 = t1;
    if (arg2 > 0) {
        p_s4 = buf1;
        hInt__initHandleFromCast(p_s4, arg3);
        v_s1 = adhoc__readWordAt0x10_002FE250(*p_s4);
        HInt__dtor(p_s4, 0x2);
    } else {
        p_s4 = buf1;
    }
    func_00445A50(v_s2, v_s1);
    p_s1 = &s2;
    v_s0 = func_00145E00(buf0[0], v_s1);
    {
        Rep *r = &D_00659FA8;
        char *d;
        if (r->sel != 0) {
            d = func_005C2560(r);
        } else {
            d = (char *)(r + 1);
            r->ref++;
        }
        p_s1->p = d;
    }
    func_005C2630(p_s1, 0, -0x1, v_s0, func_0057F260(v_s0));
    hString__allocateHandle(p_s4, p_s1);
    if (arg0 != p_s4) {
        newVal = *p_s4;
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    hStringHandle__destroy(p_s4, 0x2);
    str_release(p_s1);
    mCarGarageHandle__destroy(buf0, 0x2);
}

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

extern s32 D_00624984;
extern Rep D_00659FA8;
extern "C" void hString__initHandleFromCast(void *, s32);
extern "C" s32 func_00314AD8(s32);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" void hInt__initHandleFromCast(void *, s32);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void func_00490A40(s32, void *, s32, s32);
extern "C" char * func_005C2560(Rep *);
extern "C" s32 func_0057F260(void *);
extern "C" void func_005C2630(void *, s32, s32, void *, s32);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MUtility__GetFormatString(s32 *arg0, void *arg1, s32 arg2) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 buf4[4];
    s32 buf5[4];
    s32 buf6[4];
    s32 buf7[4];
    s32 buf8[4];
    s32 buf9[4];
    Str s10;
    s32 v_s1;
    s32 v_s0;
    s32 *p_s2;
    Str *p_s1;
    s32 newVal;
    s32 oldVal;
    if (!(((s32)arg1 < 0x2))) {
        hString__initHandleFromCast(buf0, arg2);
        v_s1 = func_00314AD8(buf0[0]);
        hStringHandle__destroy(buf0, 0x2);
        hInt__initHandleFromCast(buf0, arg2 + 0x4);
        v_s0 = adhoc__readWordAt0x10_002FE250(buf0[0]);
        HInt__dtor(buf0, 0x2);
        p_s2 = buf1;
        func_00490A40(D_00624984, p_s2, v_s1, v_s0);
        p_s1 = &s10;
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
        func_005C2630(p_s1, 0, -0x1, p_s2, func_0057F260(p_s2));
        hString__allocateHandle(buf0, p_s1);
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
        hStringHandle__destroy(buf0, 0x2);
        str_release(p_s1);
    }
}

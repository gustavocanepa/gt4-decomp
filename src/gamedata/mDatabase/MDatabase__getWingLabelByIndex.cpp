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

extern "C" void hInt__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32 arg0);
extern "C" void HInt__dtor(void *arg0, s32 arg1);
extern "C" u32 func_004486A8(s32 arg0, void *arg1, s32 arg2);
extern "C" char * func_005C2560(Rep *);
extern "C" s32 func_0057F260(void *);
extern "C" void * func_005C2630(void *, s32, s32, void *, s32);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MDatabase__getWingLabelByIndex(s32 *arg0, s32 arg1, void *arg2) {
    s32 buf0[64];
    s32 h[4];
    s32 spare[4];
    Str s;
    s32 *p_s1;
    Str *p_s3;
    s32 *p_s0;
    s32 k;
    s32 newVal;
    s32 oldVal;

    if (arg1 > 0) {
        p_s1 = h;
        hInt__initHandleFromCast(p_s1, arg2);
        k = adhoc__readWordAt0x10_002FE250(p_s1[0]);
        HInt__dtor(p_s1, 2);
        if (func_004486A8(k, buf0, 0x100) < 0x100u) {
            p_s3 = &s;
            p_s0 = buf0;
            {
                Rep *r = &D_00659FA8;
                char *d;
                if (r->sel != 0) {
                    d = func_005C2560(r);
                } else {
                    d = (char *)(r + 1);
                    r->ref++;
                }
                p_s3->p = d;
            }
            func_005C2630(p_s3, 0, -0x1, p_s0, func_0057F260(p_s0));
            hString__allocateHandle(p_s1, p_s3);
            if (arg0 != p_s1) {
                newVal = *p_s1;
                if (newVal != 0) {
                    RefCounter__retain(newVal);
                }
                oldVal = *arg0;
                if (oldVal != 0) {
                    RefCounter__release(oldVal);
                }
                *arg0 = newVal;
            }
            hStringHandle__destroy(p_s1, 0x2);
            str_release(p_s3);
        }
    }
}

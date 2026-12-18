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
extern "C" s32 hModule__getName(s32);
extern "C" char * func_005C2560(Rep *);
extern "C" s32 func_0057F260(s32);
extern "C" void func_005C2630(void *, s32, s32, s32, s32);
extern "C" void func_002EAD08(void *, void *, void *);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void func_002EAEF0(s32 *arg0, void *arg1) {
    Str s0;
    Str *p_s2;
    s32 v_s0;
    p_s2 = &s0;
    v_s0 = hModule__getName(*(s32 *)(char *)arg1);
    {
        Rep *r = &D_00659FA8;
        char *d;
        if (r->sel != 0) {
            d = func_005C2560(r);
        } else {
            d = (char *)(r + 1);
            r->ref++;
        }
        p_s2->p = d;
    }
    func_005C2630(p_s2, 0, -0x1, v_s0, func_0057F260(v_s0));
    func_002EAD08(arg0, &s0, arg1);
    str_release(&s0);
}

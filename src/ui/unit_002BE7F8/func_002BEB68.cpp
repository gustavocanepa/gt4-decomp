#include "types.h"

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct S00659988 { const char *name; };
struct Str { char *p; };
struct Self {
    char pad0[0x2D8];
    Str s;
    s32 h;
};

extern "C" void RefHandle__destroy_0021B340(void *, int);
extern "C" void ui__adjustArg1By0x30ToRefHandle_copyRetained(s32 *, Self *);
extern "C" s32 mWindowContextHandle__destroy(void *, int);
extern "C" void func_0026AC20(s32 *, s32, Str *, s32, s32, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(Rep *);

static inline bool empty(Str *s) { return ((Rep *)(s->p - 0x10))->len == 0; }

extern "C" void func_002BEB68(Self *self, Str *src) {
    s32 h[4];
    s32 h2[4];
    Str *dst = &self->s;
    if (src != dst) {
        {
            Rep *q = (Rep *)(*(s32 *)&dst->p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
        {
            char *d = src->p;
            Rep *r = (Rep *)(d - 0x10);
            if (r->sel != 0) {
                d = func_005C2560(r);
            } else {
                r->ref++;
            }
            dst->p = d;
        }
    }
    if (empty(dst)) return;
    {
        s32 *ph = h2;
        s32 *dh = &self->h;
        ui__adjustArg1By0x30ToRefHandle_copyRetained(ph, self);
        func_0026AC20(h, *ph, dst, 1, 0, 1);
        if (dh != h) {
            s32 nv = h[0];
            if (nv != 0) RefCounter__retain(nv);
            if (*dh != 0) RefCounter__release(*dh);
            *dh = nv;
        }
        RefHandle__destroy_0021B340(h, 2);
        mWindowContextHandle__destroy(ph, 2);
    }
}

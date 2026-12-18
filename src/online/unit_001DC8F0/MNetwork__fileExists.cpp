#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct S00659988 {
    const char *name;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct VEntryV {
    s16 delta;
    s16 index;
    void (*fn)(void *, void *);
};

struct VObj {
    char pad[4];
    char *vtbl;
};

extern char D_006959D8[];

extern "C" void mNetworkHandle__destroy(void *, int);
extern "C" void mNetwork__initHandleFromCast(void *, void *);
extern "C" void func_001F7CB8(void *, void *, const char *, s32, s32, s32, s32, s32);
extern "C" void hArrayHandle__destroy(void *, int);
extern "C" s32 hArray__size(void *);
extern "C" void HInt__dtor(void *, int);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" s32 RefHandle__initRetained_002FC840(void *, void *);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);
extern "C" struct S00659988 *typeInfo__Char(void);

static inline void str_release(Str *s) {
    Rep *q = ((Rep **)s)[0] - 1;
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

static inline const char *c_str(Str *t) {
    s32 len = *(s32 *)(t->p - 0x10);
    if (len == 0) return D_006959D8;
    t->p[len] = 0;
    return t->p;
}

static inline void vcall18(Str *ret, VObj *o) {
    VEntryV *e = (VEntryV *)(o->vtbl + 0x18);
    e->fn(ret, (char *)o + e->delta);
}

extern "C" void MNetwork__fileExists(void **arg0, void *arg1, s32 arg2, VObj **arg3) {
    Str sp0;
    if (arg2 > 0) {
        Str t;
        Str h;
        Str *pt;
        const char *c;
        mNetwork__initHandleFromCast(&sp0, arg1);
        pt = &t;
        vcall18(pt, *arg3);
        c = c_str(pt);
        str_release(pt);
        func_001F7CB8(pt, sp0.p, c, 0, 100000000, -1, 0, 1);
        if (pt->p == 0) {
            Str *ph = &h;
            s32 zero = 0;
            RefHandle__initRetained_002FC840(ph, &zero);
            if ((void *)arg0 != (void *)ph) {
                void *p = ph->p;
                if (p != 0) {
                    RefCounter__retain(p);
                }
                if (*arg0 != 0) {
                    RefCounter__release(*arg0);
                }
                *arg0 = p;
            }
            HInt__dtor(ph, 2);
            hArrayHandle__destroy(pt, 2);
            mNetworkHandle__destroy(&sp0, 2);
        } else {
            Str *ph;
            s32 nz = hArray__size(pt->p) != 0;
            ph = &h;
            adhoc__boxInt(ph, nz);
            if ((void *)arg0 != (void *)ph) {
                void *p = ph->p;
                if (p != 0) {
                    RefCounter__retain(p);
                }
                if (*arg0 != 0) {
                    RefCounter__release(*arg0);
                }
                *arg0 = p;
            }
            HInt__dtor(ph, 2);
            hArrayHandle__destroy(pt, 2);
            mNetworkHandle__destroy(&sp0, 2);
        }
    }
}

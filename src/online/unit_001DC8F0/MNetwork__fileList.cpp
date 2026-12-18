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

struct VEntryI {
    s16 delta;
    s16 index;
    s32 (*fn)(void *);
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

extern "C" void func_001F7CB8(void *, void *, const char *, s32, s32, s32, s32, s32);
extern "C" void mNetworkHandle__destroy(void *, int);
extern "C" void mNetwork__initHandleFromCast(void *, void *);
extern "C" void hArrayHandle__destroy(void *, int);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);
extern "C" struct S00659988 *typeInfo__Char(void);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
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

static inline s32 vcall58(VObj *o) {
    VEntryI *e = (VEntryI *)(o->vtbl + 0x58);
    return e->fn((char *)o + e->delta);
}

static inline void vcall18(Str *ret, VObj *o) {
    VEntryV *e = (VEntryV *)(o->vtbl + 0x18);
    e->fn(ret, (char *)o + e->delta);
}

extern "C" void MNetwork__fileList(void **arg0, void *arg1, s32 arg2, VObj **arg3) {
    Str h;
    Str ctx;
    const char *name;
    s32 a, b, c, d, e;
    name = 0;
    if (arg2 > 0) {
        vcall18(&h, arg3[0]);
        name = c_str(&h);
        str_release(&h);
    }
    a = 0;
    if (arg2 >= 2) a = vcall58(arg3[1]);
    b = 100000000;
    if (arg2 >= 3) b = vcall58(arg3[2]);
    c = -1;
    if (arg2 >= 4) c = vcall58(arg3[3]);
    d = 0;
    if (arg2 >= 5) d = vcall58(arg3[4]);
    e = 0x40;
    if (arg2 >= 6) e = vcall58(arg3[5]);
    Str *pc = &ctx;
    mNetwork__initHandleFromCast(pc, arg1);
    func_001F7CB8(&h, pc->p, name, a, b, c, d, e);
    if ((void *)arg0 != (void *)&h) {
        void *p = h.p;
        if (p != 0) {
            RefCounter__retain(p);
        }
        if (*arg0 != 0) {
            RefCounter__release(*arg0);
        }
        *arg0 = p;
    }
    hArrayHandle__destroy(&h, 2);
    mNetworkHandle__destroy(pc, 2);
}

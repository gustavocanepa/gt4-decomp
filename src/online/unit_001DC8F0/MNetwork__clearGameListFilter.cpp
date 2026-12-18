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

struct Handle {
    void *p;
    char pad[0x1C];
};

struct VEntry {
    short delta;
    short index;
    void (*fn)(Str *, void *);
};

struct Obj {
    char pad0[4];
    char *vtbl;
};

extern char D_006959D8[];

extern "C" void mNetworkHandle__destroy(void *arg0, int arg1);
extern "C" void mNetwork__initHandleFromCast(void *arg0, void *arg1);
extern "C" int func_001F48E0(void *ctx, const char *name);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, int arg1);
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

extern "C" void MNetwork__clearGameListFilter(void **arg0, void *arg1, s32 arg2, void **arg3) {
    if (arg2 > 0) {
        Handle h;
        Str s;
        Str *ps;
        int res;

        mNetwork__initHandleFromCast(&h, arg1);
        {
            Obj *o = *(Obj **)arg3;
            void *hp;
            VEntry *e;
            ps = &s;
            hp = h.p;
            e = (VEntry *)(o->vtbl + 0x18);
            e->fn(ps, (char *)o + e->delta);
            res = func_001F48E0(hp, c_str(ps));
        }
        str_release(ps);
        mNetworkHandle__destroy(&h, 2);
        adhoc__boxInt(&h, res);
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
        HInt__dtor(&h, 2);
    }
}

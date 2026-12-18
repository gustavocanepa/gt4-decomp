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
    char pad[0xC];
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
extern "C" int func_001F61D8(void *ctx, const char *name);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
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

extern "C" void MNetwork__accountName2AccountID(void **arg0, void *arg1, s32 arg2, void **arg3) {
    if (arg2 > 0) {
        Handle res;
        Handle ctx;
        s32 spare[4];
        Str s;
        Str *ps;
        Handle *pc;
        void *hp;

        pc = &ctx;
        mNetwork__initHandleFromCast(pc, arg1);
        hp = pc->p;
        {
            Obj *o = *(Obj **)arg3;
            VEntry *e;
            ps = &s;
            e = (VEntry *)(o->vtbl + 0x18);
            e->fn(ps, (char *)o + e->delta);
        }
        adhoc__boxInt(&res, func_001F61D8(hp, c_str(ps)));
        if ((void *)arg0 != (void *)&res) {
            void *p = res.p;
            if (p != 0) {
                RefCounter__retain(p);
            }
            if (*arg0 != 0) {
                RefCounter__release(*arg0);
            }
            *arg0 = p;
        }
        HInt__dtor(&res, 2);
        str_release(ps);
        mNetworkHandle__destroy(pc, 2);
    }
}

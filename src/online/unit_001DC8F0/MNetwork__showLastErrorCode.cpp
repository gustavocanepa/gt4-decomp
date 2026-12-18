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
extern char D_006959E8[];

extern "C" void MNetwork__getLastErrorCode(void *arg0);
extern "C" void func_0023B478(void *arg0);
extern "C" void func_0023CA78(void *arg0, const char *arg1, const char *arg2);
extern "C" void mShellHandle__destroy(void *arg0, int arg1);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, int arg1);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);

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

extern "C" void MNetwork__showLastErrorCode(void **arg0) {
    Handle h;
    Str s;
    Str *ps;
    MNetwork__getLastErrorCode(arg0);
    func_0023B478(&h);
    {
        Obj *o = *(Obj **)arg0;
        void *hp;
        VEntry *e;
        ps = &s;
        hp = h.p;
        e = (VEntry *)(o->vtbl + 0x18);
        e->fn(ps, (char *)o + e->delta);
        func_0023CA78(hp, c_str(ps), D_006959E8);
    }
    str_release(ps);
    mShellHandle__destroy(&h, 2);
    adhoc__boxInt(&h, 1);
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

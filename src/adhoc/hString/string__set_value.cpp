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
    s32 pad[3];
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

extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__initHandleFromCast(void *arg0);
extern "C" void func_00314928(s32 arg0, Str *arg1);

extern "C" void string__set_value(void *arg0, s32 arg1, s32 n, Obj **args) {
    s32 tmp[4];
    Str s;
    Str *ps;
    hString__initHandleFromCast(tmp);
    {
        Obj *o = *args;
        s32 h;
        VEntry *e;
        ps = &s;
        h = tmp[0];
        e = (VEntry *)(o->vtbl + 0x18);
        e->fn(ps, (char *)o + e->delta);
        func_00314928(h, ps);
    }
    {
        Rep *q = (Rep *)(ps->p - 0x10);
        if (--q->ref == 0) {
            s32 cap = q->cap + 0x10;
            adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
        }
    }
    hStringHandle__destroy(tmp, 2);
}

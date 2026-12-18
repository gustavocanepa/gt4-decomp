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
    char pad[12];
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

extern char D_00698320[];

extern "C" void mPipeHandle__destroy(void *arg0, int arg1);
extern "C" void mPipe__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_00227BE0(s32 arg0, const char *arg1);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);

static inline const char *c_str(Str *s) {
    s32 len = ((Rep *)s->p)[-1].len;
    if (len == 0) return D_00698320;
    s->p[len] = 0;
    return s->p;
}

extern "C" void MPipe__put(void *arg0, void *arg1, s32 arg2, Obj **arg3) {
    if (arg2 > 0) {
        s32 buf[8];
        Str s;
        mPipe__initHandleFromCast(buf, arg1);
        Str *ps = &s;
        s32 h = buf[0];
        {
            Obj *o = *arg3;
            VEntry *e = (VEntry *)(o->vtbl + 0x18);
            e->fn(ps, (char *)o + e->delta);
        }
        func_00227BE0(h, c_str(ps));
        {
            Rep *q = (Rep *)(ps->p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
        mPipeHandle__destroy(buf, 2);
    }
}

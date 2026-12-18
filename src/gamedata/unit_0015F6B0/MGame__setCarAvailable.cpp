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

struct Hnd {
    char pad[0x10];
    char *p10;
};

extern char D_006901F0[];

extern "C" void mGameHandle__destroy(void *arg0, int arg1);
extern "C" void mGame__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_0042EA18(void *arg0, void *arg1);
extern "C" s32 func_00447BB8(s32 arg0);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);

static inline const char *c_str(Str *s) {
    s32 len = ((Rep *)s->p)[-1].len;
    if (len == 0) return D_006901F0;
    s->p[len] = 0;
    return s->p;
}

extern "C" void MGame__setCarAvailable(void *arg0, void *arg1, s32 arg2, Obj **arg3) {
    if (arg2 > 0) {
        union {
            Str s;
            s32 buf[4];
        } u;
        Obj *o = *arg3;
        VEntry *e = (VEntry *)(o->vtbl + 0x18);
        e->fn(&u.s, (char *)o + e->delta);
        s32 r = func_00447BB8((s32)c_str(&u.s));
        {
            Rep *q = (Rep *)(u.s.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
        if (r != -1) {
            mGame__initHandleFromCast(u.buf, arg1);
            char *tgt = (char *)((Hnd *)u.buf[0])->p10 + 0x36550;
            func_0042EA18(tgt, (void *)r);
            mGameHandle__destroy(u.buf, 2);
        }
    }
}

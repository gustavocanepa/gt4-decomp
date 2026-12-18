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

struct VEntryInt {
    short delta;
    short index;
    s32 (*fn)(void *);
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
extern "C" void func_004307D0(void *arg0, const char *arg1);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);

static inline const char *c_str(Str *s) {
    s32 len = ((Rep *)s->p)[-1].len;
    if (len == 0) return D_006901F0;
    s->p[len] = 0;
    return s->p;
}

extern "C" void MGame__setEntryCarCode(void *arg0, void *arg1, s32 arg2, Obj **arg3) {
    if (arg2 >= 3) {
        union {
            s32 buf[4];
            Str s;
        } u;
        mGame__initHandleFromCast(u.buf, arg1);
        s32 h = u.buf[0];
        char *base = ((Hnd *)h)->p10;
        {
            Obj *o1 = arg3[0];
            VEntryInt *e1 = (VEntryInt *)(o1->vtbl + 0x58);
            s32 n = e1->fn((char *)o1 + e1->delta);
            base += n * 0x68;
        }
        mGameHandle__destroy(u.buf, 2);
        char *tgt = base + 0xD8;
        {
            Obj *o2 = arg3[1];
            VEntry *e = (VEntry *)(o2->vtbl + 0x18);
            e->fn(&u.s, (char *)o2 + e->delta);
        }
        func_004307D0(tgt, c_str(&u.s));
        {
            Rep *q = (Rep *)(u.s.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
        {
            Obj *o3 = arg3[2];
            VEntryInt *e3 = (VEntryInt *)(o3->vtbl + 0x58);
            *(s32 *)(tgt + 0x48) = e3->fn((char *)o3 + e3->delta);
        }
    }
}

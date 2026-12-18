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

extern char D_00698E18[];

extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void mSoundHandle__destroy(void *arg0, int arg1);
extern "C" void *mSound__initHandleFromCast(void *arg0);
extern "C" void ui__forwardSecondArgument(s32 a0, const char *a1);

static inline const char *c_str(Str *s) {
    s32 len = ((Rep *)s->p)[-1].len;
    if (len == 0) {
        return D_00698E18;
    }
    s->p[len] = 0;
    return s->p;
}

extern "C" void MSound__play(void *arg0, void *arg1, s32 n, Obj **args) {
    if (n > 0) {
        s32 tmp[8];
        Str s;
        Str *ps;
        s32 h;
        const char *name;
        mSound__initHandleFromCast(tmp);
        {
            Obj *o = *args;
            VEntry *e;
            ps = &s;
            h = tmp[0];
            e = (VEntry *)(o->vtbl + 0x18);
            e->fn(ps, (char *)o + e->delta);
        }
        name = c_str(ps);
        {
            Rep *q = (Rep *)(*(s32 *)&ps->p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
        ui__forwardSecondArgument(h, name);
        mSoundHandle__destroy(tmp, 2);
    }
}

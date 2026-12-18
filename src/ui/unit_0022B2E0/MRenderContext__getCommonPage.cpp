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
    s16 delta;
    s16 index;
    void (*fn)(Str *, void *);
};

struct Obj {
    char pad0[4];
    char *vtbl;
};

extern char D_006984E0[];
extern "C" void mRenderContextHandle__destroy(void *, s32) throw();
extern "C" void mRenderContext__initHandleFromCast(void *) throw();
extern "C" s32 func_00231FC8(void *, const char *);
extern "C" void mRootWindowHandle__initRetained(void *, s32 *);
extern "C" void mRootWindowHandle__destroy(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" struct S00659988 *typeInfo__Char(void);

static inline const char *c_str(Str *s) {
    s32 len = ((Rep *)s->p)[-1].len;
    if (len == 0) return D_006984E0;
    s->p[len] = 0;
    return s->p;
}

extern "C" void MRenderContext__getCommonPage(s32 *arg0, s32 arg1, s32 count, Obj **arg3) {
    s32 buf[8];
    Str s;
    s32 sp30;
    if (count > 0) {
        void *owner;
        s32 found;
        mRenderContext__initHandleFromCast(buf);
        owner = (void *)buf[0];
        Str *ps = &s;
        {
            Obj *o = *arg3;
            VEntry *e = (VEntry *)(o->vtbl + 0x18);
            e->fn(ps, (char *)o + e->delta);
        }
        found = func_00231FC8(owner, c_str(ps));
        {
            Rep *q = (Rep *)(ps->p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
        mRenderContextHandle__destroy(buf, 2);
        if (found != 0) {
            sp30 = found;
            mRootWindowHandle__initRetained(buf, &sp30);
            if (arg0 != buf) {
                s32 v = buf[0];
                if (v != 0) {
                    RefCounter__retain(v);
                }
                if (*arg0 != 0) {
                    RefCounter__release(*arg0);
                }
                *arg0 = v;
            }
            mRootWindowHandle__destroy(buf, 2);
        }
    }
}

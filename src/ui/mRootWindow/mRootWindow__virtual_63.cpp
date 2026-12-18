#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Heap {
    const char *name;
};

/* 16-byte String slot: dat pointer, padded to the 0x10 stack stride */
struct Slot {
    char *p;
    s32 pad[3];
};

struct VEntry3 {
    short delta;
    short index;
    void (*fn)(void *self, void *a, void *b);
};

struct VObj3 {
    char pad0[4];
    VEntry3 *vtbl;
};

struct RootWindowObj {
    char pad0[0xE8];
    s32 flags;
};

extern Rep D_00659FA8;

extern "C" void mSceneViewFace__noOp(void);
extern "C" s32 func_0025C110(void *arg0);
extern "C" void func_00229D18(void *out, s32 v);
extern "C" const char *hModule__getName(void *arg0);
extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s);
extern "C" Slot *func_005C2630(Slot *str, s32 pos, s32 n1, const char *s, s32 n2);
extern "C" Heap *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);

extern "C" void mRootWindow__virtual_63(RootWindowObj *arg0, VObj3 *arg1) {
    Slot a;
    Slot b;
    mSceneViewFace__noOp();
    if (arg0->flags & 0x10) {
        func_00229D18(&a, func_0025C110(arg0));
        Slot *ps = &b;
        const char *src = hModule__getName(arg0);
        {
            Rep *r = &D_00659FA8;
            char *d;
            if (r->sel != 0) {
                d = func_005C2560(r);
            } else {
                d = (char *)(r + 1);
                r->ref++;
            }
            ps->p = d;
            func_005C2630(ps, 0, -1, src, func_0057F260(src));
        }
        {
            VEntry3 *e = &arg1->vtbl[54];
            e->fn((char *)arg1 + e->delta, &a, ps);
        }
        {
            Rep *q = (Rep *)(ps->p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
        {
            Rep *q = (Rep *)(a.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
    }
}

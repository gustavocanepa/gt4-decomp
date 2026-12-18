#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};
struct mScaleBarLayout {
    char pad0[0xF8];
    s32 h;
    s32 h2;
};

extern Rep D_00659FA8;
extern char D_00698B88[];
extern char D_00698B98[];
extern "C" void mSceneViewFace__noOp(void);
extern "C" char * func_005C2560(Rep *);
extern "C" s32 func_0057F260(void *);
extern "C" void func_005C2630(void *, s32, s32, void *, s32);
extern "C" s32 HSymID__GetID(void *);
extern "C" void func_003069F8(void *, void *, void *);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void mScaleBar__virtual_63(mScaleBarLayout *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    Str s2;
    s32 buf3[4];
    Str s4;
    char *v_s1;
    Str *p_s0;
    s32 t1;
    s32 t2;
    mSceneViewFace__noOp();
    v_s1 = (char *)&D_00698B88;
    p_s0 = &s2;
    {
        Rep *r = &D_00659FA8;
        char *d;
        if (r->sel != 0) {
            d = func_005C2560(r);
        } else {
            d = (char *)(r + 1);
            r->ref++;
        }
        p_s0->p = d;
    }
    func_005C2630(p_s0, 0, -0x1, v_s1, func_0057F260(v_s1));
    t1 = HSymID__GetID(p_s0);
    buf0[0] = t1;
    func_003069F8(arg0, &arg0->h, buf0);
    str_release(p_s0);
    v_s1 = (char *)&D_00698B98;
    p_s0 = &s4;
    {
        Rep *r = &D_00659FA8;
        char *d;
        if (r->sel != 0) {
            d = func_005C2560(r);
        } else {
            d = (char *)(r + 1);
            r->ref++;
        }
        p_s0->p = d;
    }
    func_005C2630(p_s0, 0, -0x1, v_s1, func_0057F260(v_s1));
    t2 = HSymID__GetID(p_s0);
    buf0[0] = t2;
    func_003069F8(arg0, &arg0->h2, buf0);
    str_release(p_s0);
}

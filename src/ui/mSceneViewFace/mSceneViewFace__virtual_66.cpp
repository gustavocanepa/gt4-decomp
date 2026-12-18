/* compiler: ee-gcc2.96-no-strict-aliasing */
/**
 * Implementation and interface bindings for mSceneViewFace.
 * Handles component initialization, virtual method dispatch, and subsystem updates.
 */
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

struct Obj;

struct VObj {
    char pad0[4];
    char *vtbl;
};

struct VEntryCall {
    short delta;
    short index;
    void (*fn)(void *, s32 *, s32, void *);
};

extern Rep D_00659FA8;

extern "C" void *RefHandle__initEmpty_002FA120(void *arg0);
extern "C" void hFunctionObjectHandle__destroy(void *arg0, int arg1);
extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s);
extern "C" void func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" s32 HSymID__GetID(Str *s);
extern "C" void func_003069F8(Obj *obj, void *h, s32 *val);
extern "C" void RefHandle__initEmpty_0030BB18(void *h);
extern "C" void mUpdateContextHandle__initRetained(void *h, s32 *val);
extern "C" void mUpdateContextHandle__destroy(void *h, int flags);
extern "C" void RefHandle__destroy_00309378(void *h, int flags);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);

struct Value {
    s32 p;
    Value() { RefHandle__initEmpty_0030BB18(this); }
};

struct MethodHandle {
    s32 p;
    s32 pad[3];
    MethodHandle() { RefHandle__initEmpty_002FA120(this); }
    ~MethodHandle() { hFunctionObjectHandle__destroy(this, 2); }
};

static inline void vcall20(VObj *o, s32 *ret, s32 n, void *args) {
    VEntryCall *e = (VEntryCall *)(o->vtbl + 0xA8);
    e->fn((char *)o + e->delta, ret, n, args);
}

#define DESTROY_ARGS()                          \
    {                                           \
        Value *q = args + 1;                    \
        while (args != q) {                     \
            --q;                                \
            RefHandle__destroy_00309378(q, 2);                \
        }                                       \
    }

extern "C" void mSceneViewFace__virtual_66(Obj *self, s32 arg1) {
    s32 newVal;
    s32 oldVal;
    MethodHandle h;
    s32 ret[4];
    Str s;
    s32 *pv;
    pv = ret;
    {
        Str *ps = &s;
        const char *src = "onUnload";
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
        *pv = HSymID__GetID(ps);
        func_003069F8(self, &h, pv);
        {
            Rep *q = (Rep *)(ps->p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
    }
    if (h.p != 0) {
        RefHandle__initEmpty_0030BB18(pv);
        {
            Value args[1];
            s32 tmp[4];
            s32 v1;
            s32 *p0;
            Value *dst;

            p0 = tmp;
            dst = args;
            v1 = arg1;
            mUpdateContextHandle__initRetained(p0, &v1);
            if (dst != (Value *)p0) {
                newVal = *p0;
                if (newVal != 0) {
                    RefCounter__retain(newVal);
                }
                oldVal = dst->p;
                if (oldVal != 0) {
                    RefCounter__release(oldVal);
                }
                dst->p = newVal;
            }
            mUpdateContextHandle__destroy(p0, 2);
            vcall20((VObj *)h.p, pv, 1, args);
            DESTROY_ARGS();
            RefHandle__destroy_00309378(pv, 2);
        }
    }
}

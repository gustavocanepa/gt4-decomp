#include "types.h"

/* The widget module shares these event and diagnostic strings. Referencing
 * the original pool symbols lets the complete link verify their addresses. */
extern const char onFocusEnterName[] __asm__("D_00699FA0");
extern const char invalidEventResultMessage[] __asm__("D_00699EF0");
extern const char widgetSourceFile[] __asm__("D_00699F30");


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

struct VObj {
    char pad0[4];
    char *vtbl;
};

struct VEntry {
    short delta;
    short index;
    s32 (*fn)(void *);
};

struct VEntryCall {
    short delta;
    short index;
    void (*fn)(void *, s32 *, s32, void *);
};

struct Obj {
    char pad0[0x9C];
    s32 flags;
};

extern Rep D_00659FA8;

extern "C" Obj *func_0028EA18(s32 a);
extern "C" void *func_002319C0(s32 a);
extern "C" void func_00235CF8(void *p);
extern "C" s32 ui__testBit12At0x98(Obj *arg0);
extern "C" void *RefHandle__initEmpty_002FA120(void *arg0);
extern "C" void hFunctionObjectHandle__destroy(void *arg0, int arg1);
extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s);
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" s32 HSymID__GetID(Str *s);
extern "C" void func_003069F8(Obj *obj, void *h, s32 *val);
extern "C" void RefHandle__initEmpty_0030BB18(void *h);
extern "C" void RefHandle__initRetained_00309348(void *h, s32 *val);
extern "C" void RefHandle__destroy_00309378(void *h, int flags);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);
extern "C" void func_005DB110(const char *fmt, const char *file, s32 line);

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

static inline s32 vcall10(VObj *o) {
    VEntry *e = (VEntry *)(o->vtbl + 0x58);
    return e->fn((char *)o + e->delta);
}

static inline void vcall20(VObj *o, s32 *ret, s32 n, void *args) {
    VEntryCall *e = (VEntryCall *)(o->vtbl + 0xA8);
    e->fn((char *)o + e->delta, ret, n, args);
}

struct VEntryVoid {
    short delta;
    short index;
    void (*fn)(void *);
};

static inline void vcall3D(VObj *o) {
    VEntryVoid *e = (VEntryVoid *)(o->vtbl + 0x1E8);
    e->fn((char *)o + e->delta);
}

#define DESTROY_ARGS()                          \
    {                                           \
        Value *q = args + 2;                    \
        while (args != q) {                     \
            --q;                                \
            RefHandle__destroy_00309378(q, 2);                \
        }                                       \
    }

extern "C" s32 mWidget__onFocusEnter(Obj *self, s32 arg1, s32 arg2) {
    s32 newVal;
    s32 oldVal;

    if (func_0028EA18(arg2) == self) {
        vcall3D((VObj *)self);
        void *p = func_002319C0(arg1);
        if (p != 0) {
            func_00235CF8(p);
        }
    }
    if (ui__testBit12At0x98(self) != 0 && (self->flags & 0x800)) {
        MethodHandle h;
        s32 ret[4];
        Str s;
        s32 *pv;
        pv = ret;
        {
            Str *ps = &s;
            const char *src = onFocusEnterName;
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
            s32 r;
            RefHandle__initEmpty_0030BB18(pv);
            {
                Value args[2];
                s32 tmp[4];
                s32 v1;
                s32 v2;
                s32 *p0;
                Value *dst;

                p0 = tmp;
                dst = args;
                v1 = arg1;
                RefHandle__initRetained_00309348(p0, &v1);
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
                RefHandle__destroy_00309378(p0, 2);

                dst = &args[1];
                v2 = arg2;
                RefHandle__initRetained_00309348(p0, &v2);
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
                RefHandle__destroy_00309378(p0, 2);

                vcall20((VObj *)h.p, pv, 2, args);
                if (*pv != 0) {
                    r = vcall10((VObj *)*pv);
                    DESTROY_ARGS();
                    RefHandle__destroy_00309378(pv, 2);
                    return r;
                }
                func_005DB110(invalidEventResultMessage, widgetSourceFile, 0xAE1);
                DESTROY_ARGS();
                RefHandle__destroy_00309378(pv, 2);
            }
        } else {
            self->flags &= ~0x800;
        }
    }
    return 0;
}

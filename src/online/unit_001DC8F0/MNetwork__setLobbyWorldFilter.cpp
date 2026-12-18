/* Default project compiler (ee-gcc 2.96 -O2 -G0 -fno-exceptions): no compiler marker. */
#include "types.h"

struct StringRep { u32 len; u32 res; u32 ref; u32 selfish; };
struct S00659988 { const char *name; };
extern char D_006959D8[];
extern char D_00695A18[];

extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void mNetworkHandle__destroy(void *, int);
extern "C" void mNetwork__initHandleFromCast(void *, s32);
extern "C" s32 func_001F2A28(char *, int, int, int, int, int, int);
extern "C" int newlib__sscanf(const char *, const char *, ...);
extern "C" void adhoc__boxInt(s32 *, s32);
extern "C" void HInt__dtor(s32 *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

struct VE18 { s16 delta; s16 index; void (*fn)(void *, void *); };
struct VEntry58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct Obj {
    char pad0[4]; char *vtbl;
    s32 num() {
        VEntry58 *e = (VEntry58 *)(vtbl + 0x58);
        return e->fn((char *)this + e->delta);
    }
};
struct Obj2 { char *p; char pad[0xC]; char *get() { return p; } };

static inline void set_bool(s32 *ret, s32 *h, s32 b) {
    adhoc__boxInt(h, b);
    if (ret != h) {
        s32 newVal = *h;
        s32 oldVal;
        if (newVal != 0)
            RefCounter__retain(newVal);
        oldVal = *ret;
        if (oldVal != 0)
            RefCounter__release(oldVal);
        *ret = newVal;
    }
    HInt__dtor(h, 2);
}
struct SS { char *p; char pad[0xC];
    const char *c_str() {
        s32 len = *(s32 *)(p - 0x10);
        if (len == 0) return D_006959D8;
        p[len] = 0;
        return p;
    }
    void set(Obj *o) {
        VE18 *e = (VE18 *)(o->vtbl + 0x18);
        e->fn(this, (char *)o + e->delta);
    }
    void release() {
        StringRep *q = (StringRep *)(p - 0x10);
        if (--q->ref == 0) {
            s32 size = q->res + 0x10;
            adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
        }
    }
};
/* Script method of MNetwork taking six arguments: four hexadecimal strings ("%x") and two
 * integers, passed to func_001F2A28 (wait parameters); with fewer arguments the defaults
 * 0, 0, 0, 0, 1, 0x40 are used. Returns a bool object.
 * The string temporary and the object handle share one 16-byte slot (union), and the virtual
 * text() call is a member of the string (set): the result pointer of the first call and
 * c_str()'s `this` are then one pseudo, as in the original ($s4, copied once to $s2). */
extern "C" void MNetwork__setLobbyWorldFilter(s32 *ret, s32 ctx, s32 argc, Obj **args) {
    int v0;
    union { SS s; Obj2 o; s32 h[4]; } u;
    int v1, v2, v3;
    s32 r;

    if (argc >= 6) {
        s32 a, b;
        u.s.set(args[0]);
        newlib__sscanf(u.s.c_str(), D_00695A18, &v0);
        u.s.release();
        u.s.set(args[1]);
        newlib__sscanf(u.s.c_str(), D_00695A18, &v1);
        u.s.release();
        u.s.set(args[2]);
        newlib__sscanf(u.s.c_str(), D_00695A18, &v2);
        u.s.release();
        u.s.set(args[3]);
        newlib__sscanf(u.s.c_str(), D_00695A18, &v3);
        u.s.release();
        a = args[4]->num();
        b = args[5]->num();
        mNetwork__initHandleFromCast(&u.o, ctx);
        r = func_001F2A28(u.o.get(), v0, v1, v2, v3, a, b);
        mNetworkHandle__destroy(&u.o, 2);
    } else {
        mNetwork__initHandleFromCast(&u.o, ctx);
        r = func_001F2A28(u.o.get(), 0, 0, 0, 0, 1, 0x40);
        mNetworkHandle__destroy(&u.o, 2);
    }
    set_bool(ret, u.h, r != 0);
}

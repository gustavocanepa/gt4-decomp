#include "types.h"

struct VEntry {
    short delta;
    short index;
    int (*fn)(void *);
};

struct VObj {
    int pad;
    VEntry *vtbl;
};

static inline int vcall11(VObj *o) {
    VEntry *e = &o->vtbl[11];
    return e->fn((char *)o + e->delta);
}

struct Handle {
    void *p;
    int pad[3];
};

extern "C" {
void func_0013BDC0(Handle *h);
void func_0013BD68(Handle *h, int flags);
void *func_00147D80(void *p);
int func_0043EB60(void *ctx, int);
int func_0043EB90(void *ctx);
int func_0043EBB8(void *ctx);
int func_0043EBE0(void *ctx);
void adhoc__boxInt(void *, s32);
void RefCounter__retain(s32);
void RefCounter__release(s32);
void HInt__dtor(void *, s32);
}

extern "C" void MCarGarage__getGearSetting(s32 *ret, int a1, int a2, VObj **args) {
    union {
        Handle h;
        s32 buf[4];
    } t;
    func_0013BDC0(&t.h);
    void *ctx = func_00147D80(t.h.p);
    func_0013BD68(&t.h, 2);
    int r;
    switch (vcall11(args[0])) {
    case 0:
        r = func_0043EB60(ctx, 0);
        break;
    case 1:
        r = func_0043EB60(ctx, 1);
        break;
    case 2:
        r = func_0043EB60(ctx, 2);
        break;
    case 3:
        r = func_0043EB60(ctx, 3);
        break;
    case 4:
        r = func_0043EB60(ctx, 4);
        break;
    case 5:
        r = func_0043EB60(ctx, 5);
        break;
    case 6:
        r = func_0043EB60(ctx, 6);
        break;
    case 7:
        r = func_0043EB60(ctx, 7);
        break;
    case 8:
        r = func_0043EB90(ctx);
        break;
    case 9:
        r = func_0043EBB8(ctx);
        break;
    case 10:
        r = func_0043EBE0(ctx);
        break;
    default:
        r = -1;
        break;
    }
    adhoc__boxInt(t.buf, r);
    if (ret != t.buf) {
        s32 newVal = t.buf[0];
        if (newVal != 0)
            RefCounter__retain(newVal);
        s32 oldVal = *ret;
        if (oldVal != 0)
            RefCounter__release(oldVal);
        *ret = newVal;
    }
    HInt__dtor(t.buf, 2);
}

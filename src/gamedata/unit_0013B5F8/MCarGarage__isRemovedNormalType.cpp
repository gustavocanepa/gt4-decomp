#include "types.h"

struct Handle {
    void *p;
    char pad[0xC];
};

struct VEntry {
    short delta;
    short index;
    void *(*fn)(void *);
};

struct Obj {
    char pad0[4];
    char *vtbl;
};

extern "C" void mCarGarageHandle__destroy(void *arg0, int arg1);
extern "C" void mCarGarage__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 func_0044A288(void *arg0);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, int arg1);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);

static inline void *vcall(Obj *o) {
    VEntry *e = (VEntry *)(o->vtbl + 0x58);
    return e->fn((char *)o + e->delta);
}

static inline void assign(void **dst, Handle *ph) {
    if ((void *)dst != (void *)ph) {
        void *p = ph->p;
        if (p != 0) {
            RefCounter__retain(p);
        }
        if (*dst != 0) {
            RefCounter__release(*dst);
        }
        *dst = p;
    }
}

extern "C" void MCarGarage__isRemovedNormalType(void **arg0, void *arg1, s32 n, Obj **args) {
    if (n > 0) {
        Handle h0;
        Handle h;
        mCarGarage__initHandleFromCast(&h0, arg1);
        {
            s32 v = func_0044A288(vcall(*args));
            Handle *ph = &h;
            adhoc__boxInt(ph, v != 0);
            assign(arg0, ph);
            HInt__dtor(ph, 2);
        }
        mCarGarageHandle__destroy(&h0, 2);
    }
}

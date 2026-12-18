#include "types.h"

struct VEntry {
    s16 delta;
    s16 index;
    void (*fn)(void *, void *);
};

struct Target {
    int m0;
    char *vtbl;
};

struct H {
    Target *p;
    int pad[3];
};

struct T {
    void *v;
    void *get() { return v; }
    int pad[3];
};

extern "C" void mOptionMenu__initHandleFromCast(H *h, void *a);
extern "C" void mOptionMenuHandle__destroy(H *h, int in_chrg);
extern "C" void mRenderContext__initHandleFromCast(T *t, void *a);
extern "C" void mRenderContextHandle__destroy(T *t, int in_chrg);

extern "C" void MOptionMenu__applyAppend(void *self, void *a1, int count, void *arg) {
    if (count > 0) {
        T t;
        mRenderContext__initHandleFromCast(&t, arg);
        H h;
        H *ph = &h;
        mOptionMenu__initHandleFromCast(ph, a1);
        Target *o = ph->p;
        VEntry *e = (VEntry *)(o->vtbl + 0x340);
        e->fn((char *)o + e->delta, t.get());
        mOptionMenuHandle__destroy(ph, 2);
        mRenderContextHandle__destroy(&t, 2);
    }
}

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

extern "C" void mComposite__initHandleFromCast(H *h, void *a);
extern "C" void mCompositeHandle__destroy(H *h, int in_chrg);
extern "C" void mRenderContext__initHandleFromCast(T *t, void *a);
extern "C" void mRenderContextHandle__destroy(T *t, int in_chrg);

extern "C" void MComposite__clearChildren(void *self, void *a1, int count, void *arg) {
    if (count > 0) {
        H h;
        mComposite__initHandleFromCast(&h, a1);
        T t;
        mRenderContext__initHandleFromCast(&t, arg);
        Target *o = h.p;
        VEntry *e = (VEntry *)(o->vtbl + 0x318);
        e->fn((char *)o + e->delta, t.get());
        mRenderContextHandle__destroy(&t, 2);
        mCompositeHandle__destroy(&h, 2);
    }
}

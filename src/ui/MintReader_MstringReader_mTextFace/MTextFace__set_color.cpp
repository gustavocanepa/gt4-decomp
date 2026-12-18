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

extern "C" void mTextFace__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mTextFaceHandle__destroy(void *arg0, int arg1);
extern "C" void mColorObject__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mColorObjectHandle__destroy(void *arg0, int arg1);

extern "C" void MTextFace__set_color(void *self, void *a1, int count, void *arg) {
    if (count > 0) {
        H h;
        mTextFace__initHandleFromCast(&h, a1);
        T t;
        mColorObject__initHandleFromCast(&t, arg);
        Target *o = h.p;
        VEntry *e = (VEntry *)(o->vtbl + 0x1E0);
        e->fn((char *)o + e->delta, (char *)t.get() + 0x10);
        mColorObjectHandle__destroy(&t, 2);
        mTextFaceHandle__destroy(&h, 2);
    }
}

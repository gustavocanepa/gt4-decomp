#include "types.h"

struct VEntryF {
    s16 delta;
    s16 index;
    f32 (*fn)(void *);
};

struct VObj {
    char pad0[4];
    char *vtbl;
};

extern "C" void mTransformHandle__destroy(void *arg0, int arg1);
extern "C" void mTransform__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_0024BEB0(void *arg0, f32 fparg0, f32 fparg1);

extern "C" void MTransform__translate(s32 *arg0, void *arg1, s32 arg2, VObj **arg3) {
    char *h[4];
    if (arg2 == 2) {
        mTransform__initHandleFromCast(h, arg1);
        {
            char *hv = h[0];
            VObj *o = arg3[0];
            VEntryF *e = (VEntryF *)(o->vtbl + 0x60);
            f32 f = e->fn((char *)o + e->delta);
            VObj *o2 = arg3[1];
            VEntryF *e2 = (VEntryF *)(o2->vtbl + 0x60);
            func_0024BEB0(hv, f, e2->fn((char *)o2 + e2->delta));
        }
        mTransformHandle__destroy(h, 2);
    }
}

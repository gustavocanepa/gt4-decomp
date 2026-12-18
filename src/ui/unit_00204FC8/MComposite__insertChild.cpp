#include "types.h"

struct Obj {
    char pad0[4];
    char *vtbl;
};

struct VEntry {
    s16 delta;
    s16 index;
    void (*fn)(void *, s32, s32, s32);
};

extern "C" void mCompositeHandle__destroy(void *arg0, int arg1);
extern "C" void mComposite__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mRenderContextHandle__destroy(void *arg0, int arg1);
extern "C" void mRenderContext__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mWidgetHandle__destroy(void *arg0, int arg1);
extern "C" void mWidget__initHandleFromCast(void *arg0, void *arg1);

extern "C" void MComposite__insertChild(void *arg0, void *arg1, s32 n, Obj **args) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 buf3[4];
    s32 buf4[4];
    s32 buf5[4];
    s32 small = n < 3;
    if (n == 2) {
        s32 *p1;
        s32 *p2;
        mComposite__initHandleFromCast(buf0, arg1);
        p1 = buf1;
        mWidget__initHandleFromCast(p1, args);
        p2 = buf2;
        mWidget__initHandleFromCast(p2, (char *)args + 4);
        {
            Obj *o = (Obj *)buf0[0];
            VEntry *e = (VEntry *)(o->vtbl + 0x328);
            e->fn((char *)o + e->delta, 0, p1[0], p2[0]);
        }
        mWidgetHandle__destroy(p2, 2);
        mWidgetHandle__destroy(p1, 2);
        mCompositeHandle__destroy(buf0, 2);
    } else if (!small) {
        s32 *p3;
        s32 *p4;
        s32 *p5;
        mComposite__initHandleFromCast(buf0, arg1);
        p3 = buf3;
        mRenderContext__initHandleFromCast(p3, args);
        p4 = buf4;
        mWidget__initHandleFromCast(p4, (char *)args + 4);
        p5 = buf5;
        mWidget__initHandleFromCast(p5, (char *)args + 8);
        {
            Obj *o = (Obj *)buf0[0];
            VEntry *e = (VEntry *)(o->vtbl + 0x328);
            e->fn((char *)o + e->delta, p3[0], p4[0], p5[0]);
        }
        mWidgetHandle__destroy(p5, 2);
        mWidgetHandle__destroy(p4, 2);
        mRenderContextHandle__destroy(p3, 2);
        mCompositeHandle__destroy(buf0, 2);
    }
}

#include "types.h"

struct W {
    s32 pad0;
    f32 f4;
};

struct VEntry_60 {
    short delta;
    short index;
    f32 (*fn)(void *);
};

struct VObj_60 {
    char pad0[4];
    VEntry_60 *vtbl;
};

static inline f32 vcall_60(char *o) {
    VEntry_60 *e = &((VObj_60 *)o)->vtbl[12];
    return e->fn(o + e->delta);
}

extern "C" void mWidget__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 ui__add0x44ToInput_0025BF60(s32 arg0);
extern "C" void mWidgetHandle__destroy(void *arg0, int arg1);
extern "C" void adhoc__boxFloat(void *arg0, f32 fparg0);
extern "C" void HFloat__dtor(void *arg0, int arg1);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

extern "C" void MWidget__get_minimum_height(s32 *arg0, void *arg1, s32 arg2, void **arg3) {
    s32 buf[4];
    W *w;
    s32 newVal;
    s32 oldVal;
    mWidget__initHandleFromCast(buf, arg1);
    w = (W *)ui__add0x44ToInput_0025BF60(buf[0]);
    mWidgetHandle__destroy(buf, 2);
    if (arg2 == 0) {
        adhoc__boxFloat(buf, w->f4);
        if (arg0 != buf) {
            newVal = buf[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HFloat__dtor(buf, 2);
    } else if (arg2 == 1) {
        w->f4 = vcall_60((char *)*arg3);
    }
}

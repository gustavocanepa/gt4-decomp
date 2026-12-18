#include "types.h"
struct VEntry_60 { short delta; short index; float (*fn)(void *); };
struct VObj_60 { char pad0[4]; VEntry_60 *vtbl; };
static inline float vcall_60(char *o) {
    VEntry_60 *e = &((VObj_60 *)o)->vtbl[12];
    return e->fn(o + e->delta);
}
extern "C" void mOption__initHandleFromCast(void *);
extern "C" void mOptionHandle__destroy(void *, s32);
extern "C" void adhoc__boxFloat(void *, float);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HFloat__dtor(void *, s32);

struct Inner {
    char pad0[0x80];
    s32 value;
};
struct Mid {
    char pad0[0x10];
    Inner *inner;
};
struct A {
    Mid *p;
    s32 pad[3];
};

extern "C" void MOption__get_replay_bgm_volume(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    A a;
    s32 b[4];
    if (arg2 > 0) {
        mOption__initHandleFromCast(&a);
        Mid *m = a.p;
        float f = vcall_60(*arg3);
        m->inner->value = (s32)(f * 128.0f);
        mOptionHandle__destroy(&a, 2);
    } else {
        mOption__initHandleFromCast(&a);
        s32 *pb = b;
        adhoc__boxFloat(pb, (float)a.p->inner->value * 0.0078125f);
        if (arg0 != pb) {
            s32 newVal = pb[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            s32 oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HFloat__dtor(pb, 2);
        mOptionHandle__destroy(&a, 2);
    }
}

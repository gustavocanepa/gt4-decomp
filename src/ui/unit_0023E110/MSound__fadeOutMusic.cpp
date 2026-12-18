#include "types.h"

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

struct Obj_0023F9C0;

extern "C" void mSoundHandle__destroy(void *arg0, int arg1);
extern "C" void mSound__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_0023F9C0(Obj_0023F9C0 *arg0, float arg1);

struct A {
    void *p;
    s32 pad[3];
};

extern "C" void MSound__fadeOutMusic(void *arg0, void *arg1, s32 arg2, void **arg3) {
    A a;
    f32 v = 1.0f;
    if (arg2 == 1) {
        v = vcall_60((char *)*arg3);
    }
    mSound__initHandleFromCast(&a, arg1);
    func_0023F9C0((Obj_0023F9C0 *)a.p, v);
    mSoundHandle__destroy(&a, 2);
}

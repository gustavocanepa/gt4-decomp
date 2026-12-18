#include "types.h"

struct Obj {
    char pad[0x174];
    s32 f;
};

extern "C" void mCarGarageHandle__destroy(void *arg0, int arg1);
extern "C" void mCarGarage__initHandleFromCast(void *arg0, void *arg1);
extern "C" f32 func_001465D8(struct Obj *arg0);

extern "C" s32 func_00146950(void *arg0, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *q;
    s32 r;
    struct Obj *p0;
    struct Obj *p1;
    f32 t0;
    f32 t1;
    f32 d;

    r = 1;
    mCarGarage__initHandleFromCast(buf0, arg0);
    p0 = (struct Obj *)buf0[0];
    d = func_001465D8(p0);
    t0 = (f32)p0->f / d;
    q = buf1;
    mCarGarage__initHandleFromCast(q, arg1);
    p1 = (struct Obj *)q[0];
    d = func_001465D8(p1);
    t1 = (f32)p1->f / d;
    if (!(t0 < t1)) {
        r = 0;
    }
    mCarGarageHandle__destroy(q, 2);
    mCarGarageHandle__destroy(buf0, 2);
    return r;
}

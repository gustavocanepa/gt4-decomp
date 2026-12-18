#include "types.h"

extern "C" void mCarGarage__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mCarGarageHandle__destroy(void *arg0, int arg1);
extern "C" s32 func_001467A0(void *self);

extern "C" s32 func_00146B10(void *arg0, void *arg1) {
    s32 a[4];
    s32 b[4];
    s32 *pb;
    s32 x;
    s32 y;
    s32 res;

    mCarGarage__initHandleFromCast(a, arg0);
    x = func_001467A0((void *)a[0]);
    pb = b;
    mCarGarage__initHandleFromCast(pb, arg1);
    y = func_001467A0((void *)pb[0]);
    res = x < y;
    mCarGarageHandle__destroy(pb, 2);
    mCarGarageHandle__destroy(a, 2);
    return res;
}

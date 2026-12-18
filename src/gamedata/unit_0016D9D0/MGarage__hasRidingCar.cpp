#include "types.h"

extern "C" void mGarage__initHandleFromCast(void *);
extern "C" void mGarageHandle__destroy(void *, s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void MGarage__hasRidingCar(s32 *arg0) {
    s32 buf0[4];
    s32 v_s0;
    s32 flag;
    s32 t;
    mGarage__initHandleFromCast(buf0);
    v_s0 = *(s32 *)((char *)buf0[0] + 0x10);
    mGarageHandle__destroy(buf0, 0x2);
    t = ~*(s32 *)((char *)((0x10000 + v_s0)) - 0x7e38);
    flag = 0;
    if (t < 0) {
        flag = 1;
    }
    adhoc__boxInt(buf0, flag);
    if ((char *)arg0 != (char *)buf0) {
        v_s0 = buf0[0];
        if (v_s0 != 0) {
            RefCounter__retain(v_s0);
        }
        if (*(s32 *)(char *)arg0 != 0) {
            RefCounter__release(*(s32 *)(char *)arg0);
        }
        *(s32 *)(char *)arg0 = v_s0;
    }
    HInt__dtor(buf0, 0x2);
}

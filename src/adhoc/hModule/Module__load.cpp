#include "types.h"

extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void hModuleHandle__destroy(void *arg0, int arg1);
extern "C" void hModule__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 func_00305CF8(s32 arg0, s32 arg1);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__initHandleFromCast(void *arg0, s32 arg1);
extern "C" s32 adhoc__add0x10ToInput_00314920(s32 arg0);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);

extern "C" void Module__load(s32 *arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p0;
    s32 *p1;
    s32 sp0;
    s32 r;
    s32 newVal;
    s32 oldVal;

    r = 0;
    p0 = buf0;
    if (arg2 == 1) {
        hModule__initHandleFromCast(p0, arg1);
        p1 = buf1;
        hString__initHandleFromCast(p1, arg3);
        sp0 = buf0[0];
        r = func_00305CF8(sp0, adhoc__add0x10ToInput_00314920(p1[0]));
        hStringHandle__destroy(p1, 2);
        hModuleHandle__destroy(p0, 2);
    }
    adhoc__boxInt(p0, r != 0);
    if (arg0 != buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    HInt__dtor(p0, 2);
}

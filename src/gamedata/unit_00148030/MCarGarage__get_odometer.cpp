#include "types.h"

struct RefCounter;

struct Obj {
    char pad0[4];
    char *vtbl;
};

struct VEntry {
    short delta;
    short index;
    s32 (*fn)(void *);
};

extern "C" void mCarGarage__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mCarGarageHandle__destroy(void *arg0, int arg1);
extern "C" s32 gamedata__readWordAt0x14_00147D80(s32 arg0);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, u32 arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);
extern "C" void func_003434A8(u32 *arg0, u32 arg1);

extern "C" void MCarGarage__get_odometer(s32 *arg0, void *arg1, s32 n, Obj **args) {
    s32 buf[4];
    s32 newVal;
    s32 oldVal;
    u32 *s2;

    mCarGarage__initHandleFromCast(buf, arg1);
    s2 = (u32 *)((char *)gamedata__readWordAt0x14_00147D80(buf[0]) + 0x4A0);
    mCarGarageHandle__destroy(buf, 2);
    if (n > 0) {
        Obj *o = args[0];
        VEntry *e = (VEntry *)(o->vtbl + 0x58);
        s32 v = e->fn((char *)o + e->delta);
        func_003434A8(s2, v);
        return;
    }
    adhoc__boxInt(buf, *s2);
    if (arg0 != buf) {
        newVal = buf[0];
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *arg0 = newVal;
    }
    HInt__dtor(buf, 2);
}

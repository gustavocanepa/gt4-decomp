#include "types.h"

struct RefCounter;

struct Setting {
    char pad0[8];
    f32 f8;
};

struct Obj {
    char pad0[4];
    char *vtbl;
};

struct VEntry {
    short delta;
    short index;
    f32 (*fn)(void *);
};

extern "C" void mCarGarageHandle__destroy(void *arg0, int arg1);
extern "C" void mCarGarage__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 gamedata__readWordAt0x14_00147D80(s32 arg0);
extern "C" void HFloat__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxFloat(void *arg0, f32 fparg0);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);
extern "C" void func_00343698(Obj *o, f32 v);

extern "C" void MCarGarage__get_oil(s32 *arg0, void *arg1, s32 n, Obj **args) {
    s32 buf[4];
    s32 newVal;
    s32 oldVal;
    Setting *s2;

    mCarGarage__initHandleFromCast(buf, arg1);
    s2 = (Setting *)(gamedata__readWordAt0x14_00147D80(buf[0]) + 0x4A0);
    mCarGarageHandle__destroy(buf, 2);
    if (n > 0) {
        Obj *o = args[0];
        VEntry *e = (VEntry *)(o->vtbl + 0x60);
        f32 v = e->fn((char *)o + e->delta);
        func_00343698((Obj *)s2, v);
        return;
    }
    adhoc__boxFloat(buf, s2->f8);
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
    HFloat__dtor(buf, 2);
}

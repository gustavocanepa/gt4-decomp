#include "types.h"

struct VEntry {
    short delta;
    short index;
    s32 (*fn)(void *);
};

struct Obj {
    char pad0[4];
    char *vtbl;
};

extern "C" void mCarGarageHandle__destroy(void *arg0, int arg1);
extern "C" void mCarGarage__initHandleFromCast(void *arg0);
extern "C" s32 gamedata__readWordAt0x14_00147D80(s32 arg0);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" s32 race__readU8At0x137ByIndexAt0x490(s32 arg0);
extern "C" s32 race__readU8At0x138ByIndexAt0x490(s32 arg0);

extern "C" void MCarGarage__getBrakeControllerSetting(s32 *arg0, s32 arg1, s32 n, Obj **args) {
    s32 buf[4];
    s32 h;
    s32 r;
    s32 v;
    s32 newVal;
    s32 oldVal;
    mCarGarage__initHandleFromCast(buf);
    h = gamedata__readWordAt0x14_00147D80(buf[0]);
    mCarGarageHandle__destroy(buf, 2);
    {
        Obj *o = *args;
        VEntry *e = (VEntry *)(o->vtbl + 0x58);
        r = e->fn((char *)o + e->delta);
    }
    switch (r) {
    case 0:
        v = race__readU8At0x137ByIndexAt0x490(h);
        break;
    case 1:
        v = race__readU8At0x138ByIndexAt0x490(h);
        break;
    default:
        v = -1;
        break;
    }
    adhoc__boxInt(buf, v);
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
    HInt__dtor(buf, 2);
}

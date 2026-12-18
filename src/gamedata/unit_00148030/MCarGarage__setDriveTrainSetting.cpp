#include "types.h"

struct VEntry {
    short delta;
    short index;
    s32 (*fn)(void *);
};

struct VObj {
    char pad0[4];
    VEntry *vtbl;
};

struct Pair2 {
    VObj *a;
    VObj *b;
};

struct S;

struct Handle {
    S *p;
    char pad[0xC];
};

extern "C" void mCarGarageHandle__destroy(void *arg0, int arg1);
extern "C" void mCarGarage__initHandleFromCast(void *arg0, void *arg1);
extern "C" int gamedata__readWordAt0x14_00147D80(S *arg0);
extern "C" void race__writeByteAt0x136ByIndexAt0x490(s32 a, s32 b);

static inline s32 vcall(VObj *o) {
    VEntry *e = &o->vtbl[11];
    return e->fn((char *)o + e->delta);
}

extern "C" void MCarGarage__setDriveTrainSetting(void *arg0, void *arg1, s32 arg2, Pair2 *arg3) {
    Handle h;
    s32 a;
    s32 b;

    mCarGarage__initHandleFromCast(&h, arg1);
    a = gamedata__readWordAt0x14_00147D80(h.p);
    mCarGarageHandle__destroy(&h, 2);
    b = vcall(arg3->b);
    if (vcall(arg3->a) == 0) {
        race__writeByteAt0x136ByIndexAt0x490(a, b);
    }
}

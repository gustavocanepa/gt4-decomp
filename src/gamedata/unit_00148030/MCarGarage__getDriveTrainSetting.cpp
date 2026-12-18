#include "types.h"

struct Handle {
    void *p;
    char pad[0xC];
};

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
extern "C" void mCarGarage__initHandleFromCast(void *arg0, void *arg1);
extern "C" void *gamedata__readWordAt0x14_00147D80(void *arg0);
extern "C" s32 race__readU8At0x136ByIndexAt0x490(void *arg0);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void adhoc__boxInt(void *arg0, int arg1);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);

static inline s32 vcall(Obj *o) {
    VEntry *e = (VEntry *)(o->vtbl + 0x58);
    return e->fn((char *)o + e->delta);
}

extern "C" void MCarGarage__getDriveTrainSetting(void **arg0, void *arg1, s32 n, Obj **args) {
    Handle h;
    void *o;
    mCarGarage__initHandleFromCast(&h, arg1);
    o = gamedata__readWordAt0x14_00147D80(h.p);
    mCarGarageHandle__destroy(&h, 2);
    adhoc__boxInt(&h, vcall(*args) != 0 ? -1 : race__readU8At0x136ByIndexAt0x490(o));
    if ((void *)arg0 != (void *)&h) {
        void *p = h.p;
        if (p != 0) {
            RefCounter__retain(p);
        }
        if (*arg0 != 0) {
            RefCounter__release(*arg0);
        }
        *arg0 = p;
    }
    HInt__dtor(&h, 2);
}

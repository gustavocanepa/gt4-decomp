#include "types.h"

struct VEntry {
    short delta;
    short index;
    int (*fn)(void *);
};

struct VObj {
    int pad;
    VEntry *vtbl;
};

static inline int vcall11(VObj *o) {
    VEntry *e = &o->vtbl[11];
    return e->fn((char *)o + e->delta);
}

struct Handle {
    void *p;
    int pad[3];
};

extern "C" {
void mCarGarage__initHandleFromCast(Handle *h);
void mCarGarageHandle__destroy(Handle *h, int flags);
void *gamedata__readWordAt0x14_00147D80(void *p);
int race__readU8At0x158ByIndexAt0x490(void *ctx);
int race__readU8At0x15AByIndexAt0x490(void *ctx);
int race__readU8At0x15CByIndexAt0x490(void *ctx);
int race__readU8At0x159ByIndexAt0x490(void *ctx);
int race__readU8At0x15BByIndexAt0x490(void *ctx);
int race__readU8At0x15DByIndexAt0x490(void *ctx);
void adhoc__boxInt(void *, s32);
void RefCounter__retain(s32);
void RefCounter__release(s32);
void HInt__dtor(void *, s32);
}

extern "C" void MCarGarage__getLSDSetting(s32 *ret, int a1, int a2, VObj **args) {
    union {
        Handle h;
        s32 buf[4];
    } t;
    mCarGarage__initHandleFromCast(&t.h);
    void *ctx = gamedata__readWordAt0x14_00147D80(t.h.p);
    mCarGarageHandle__destroy(&t.h, 2);
    int r;
    switch (vcall11(args[0])) {
    case 0:
        r = race__readU8At0x158ByIndexAt0x490(ctx);
        break;
    case 1:
        r = race__readU8At0x15AByIndexAt0x490(ctx);
        break;
    case 2:
        r = race__readU8At0x15CByIndexAt0x490(ctx);
        break;
    case 3:
        r = race__readU8At0x159ByIndexAt0x490(ctx);
        break;
    case 4:
        r = race__readU8At0x15BByIndexAt0x490(ctx);
        break;
    case 5:
        r = race__readU8At0x15DByIndexAt0x490(ctx);
        break;
    default:
        r = -1;
        break;
    }
    adhoc__boxInt(t.buf, r);
    if (ret != t.buf) {
        s32 newVal = t.buf[0];
        if (newVal != 0)
            RefCounter__retain(newVal);
        s32 oldVal = *ret;
        if (oldVal != 0)
            RefCounter__release(oldVal);
        *ret = newVal;
    }
    HInt__dtor(t.buf, 2);
}

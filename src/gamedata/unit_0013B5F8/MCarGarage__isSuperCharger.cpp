#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

extern "C" void mCarGarage__initHandleFromCast(void *);
extern "C" s32 gamedata__readWordAt0x14_00147D80(s32);
extern "C" s32 func_0013F528(s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mCarGarageHandle__destroy(void *, s32);

extern "C" void MCarGarage__isSuperCharger(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 t1;
    s32 newVal;
    s32 oldVal;
    mCarGarage__initHandleFromCast(buf0);
    t1 = func_0013F528(gamedata__readWordAt0x14_00147D80(buf0[0]));
    p_s2 = buf1;
    adhoc__boxInt(p_s2, t1 != 0);
    if (arg0 != p_s2) {
        newVal = *p_s2;
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    HInt__dtor(p_s2, 0x2);
    mCarGarageHandle__destroy(buf0, 0x2);
}

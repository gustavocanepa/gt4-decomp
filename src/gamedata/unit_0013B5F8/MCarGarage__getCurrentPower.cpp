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

struct Obj001465D8;
struct RefCounter;

extern "C" void mCarGarage__initHandleFromCast(void *);
extern "C" f32 func_001465D8(struct Obj001465D8 *);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(RefCounter *);
extern "C" void RefCounter__release(RefCounter *);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mCarGarageHandle__destroy(void *, s32);

extern "C" void MCarGarage__getCurrentPower(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    p_s2 = buf1;
    mCarGarage__initHandleFromCast(p_s2);
    adhoc__boxInt(buf0, (s32)(func_001465D8((struct Obj001465D8 *)*p_s2) + 0x1.0p-1f));
    if (arg0 != buf0) {
        newVal = buf0[0];
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *arg0 = newVal;
    }
    HInt__dtor(buf0, 0x2);
    mCarGarageHandle__destroy(p_s2, 0x2);
}

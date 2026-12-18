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

extern "C" void mCarModel__initHandleFromCast(void *);
extern "C" f32 gamedata__readFloatAt0x8C(s32);
extern "C" void adhoc__boxFloat(void *, f32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HFloat__dtor(void *, s32);
extern "C" void mCarModelHandle__destroy(void *, s32);

extern "C" void MCarModel__get_additionalModelScale(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    p_s2 = buf1;
    mCarModel__initHandleFromCast(p_s2);
    adhoc__boxFloat(buf0, gamedata__readFloatAt0x8C(*p_s2));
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
    HFloat__dtor(buf0, 0x2);
    mCarModelHandle__destroy(p_s2, 0x2);
}

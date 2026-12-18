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

extern "C" void * mCarModel__initHandleFromCast(void *);
extern "C" void * adhoc__boxFloat(void *, f32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HFloat__dtor(void *, s32);
extern "C" void mCarModelHandle__destroy(void *, s32);

extern "C" void MCarModel__get_posInterpolateSpeed(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    mCarModel__initHandleFromCast(buf0);
    p_s2 = buf1;
    adhoc__boxFloat(p_s2, *(f32 *)((char *)buf0[0] + 0x58));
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
    HFloat__dtor(p_s2, 0x2);
    mCarModelHandle__destroy(buf0, 0x2);
}

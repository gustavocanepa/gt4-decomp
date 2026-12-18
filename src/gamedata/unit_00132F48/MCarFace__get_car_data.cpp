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

extern "C" void mCarFace__initHandleFromCast(void *);
extern "C" void mCarGarageHandle__copyRetained(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mCarGarageHandle__destroy(void *, s32);
extern "C" void mCarFaceHandle__destroy(void *, s32);

extern "C" void MCarFace__get_car_data(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    p_s2 = buf1;
    mCarFace__initHandleFromCast(p_s2);
    mCarGarageHandle__copyRetained(buf0, *p_s2 + 0x2a8);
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
    mCarGarageHandle__destroy(buf0, 0x2);
    mCarFaceHandle__destroy(p_s2, 0x2);
}

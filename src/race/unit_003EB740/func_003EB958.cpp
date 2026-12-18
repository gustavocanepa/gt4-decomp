#include "types.h"

struct Tmp {
    s32 w[4];
};

struct Obj {
    char pad[0xD0];
    s32 unkD0;
};

extern "C" void race__clearWordTripleAt0x8_0x0_0x4_00427820(Tmp *);
extern "C" void GT4_Motion__MotionSetPlayer__set(Tmp *, s32, s32);
extern "C" s32 race__readU16At0x16Via0x4(Tmp *);

extern "C" s32 func_003EB958(Obj *self) {
    if (self->unkD0 == 0)
        return 0;
    Tmp t;
    race__clearWordTripleAt0x8_0x0_0x4_00427820(&t);
    GT4_Motion__MotionSetPlayer__set(&t, 0, self->unkD0);
    return race__readU16At0x16Via0x4(&t);
}

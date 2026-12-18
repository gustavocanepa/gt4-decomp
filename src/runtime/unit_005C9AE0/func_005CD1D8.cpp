#include "types.h"

struct Obj {
    char pad[0x10];
    s32 unk10;
};

extern "C" void race__adjustArg0By0x4_00439890(int arg0);

extern "C" void func_005CD1D8(struct Obj *arg0) {
    race__adjustArg0By0x4_00439890(arg0->unk10 + 0x1650);
}

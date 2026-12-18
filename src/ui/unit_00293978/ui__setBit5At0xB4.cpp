#include "types.h"

struct Obj {
    char pad[0xB4];
    s32 unkB4;
};

extern "C" void ui__setBit5At0xB4(struct Obj *arg0, s32 arg1) {
    s32 temp = (s32)(arg1 != 0);
    s32 v = arg0->unkB4;
    v = v & ~0x20;
    v = v | (temp << 5);
    arg0->unkB4 = v;
}

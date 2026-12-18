#include "types.h"

struct Obj {
    char pad[0x98];
    s32 unk98;
};

extern "C" void ui__setBit12At0x98(struct Obj *arg0, s32 arg1) {
    s32 temp = (s32)(arg1 != 0);
    s32 v = arg0->unk98;
    v = v & ~0x1000;
    v = v | (temp << 12);
    arg0->unk98 = v;
}

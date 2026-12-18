#include "types.h"

struct Obj {
    u8 pad[0x8];
    s16 unk8;
    s16 unkA;
};

extern "C" void RaceMiniMap__writeHalfwordPairAt0xAAnd0x8(Obj *arg0, s16 arg1, s16 arg2) {
    arg0->unk8 = arg1;
    arg0->unkA = arg2;
}

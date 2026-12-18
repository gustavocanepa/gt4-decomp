#include "types.h"

struct Obj { char pad[0x9C]; s32 unk9C; };

extern "C" s32 ui__testBit5At0x9C(Obj *arg0) {
    return (arg0->unk9C >> 5) & 1;
}

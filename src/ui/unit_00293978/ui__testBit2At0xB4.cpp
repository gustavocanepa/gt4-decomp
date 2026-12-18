#include "types.h"

struct Obj { char pad[0xB4]; s32 unkB4; };

extern "C" s32 ui__testBit2At0xB4(Obj *arg0) {
    return (arg0->unkB4 >> 2) & 1;
}

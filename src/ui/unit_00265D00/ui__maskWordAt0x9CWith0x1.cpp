#include "types.h"

struct Obj { char pad[0x9C]; s32 unk9C; };

extern "C" s32 ui__maskWordAt0x9CWith0x1(Obj *arg0) {
    return arg0->unk9C & 1;
}

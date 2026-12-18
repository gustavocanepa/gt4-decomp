#include "types.h"

struct Obj { char pad[0xE8]; s32 unkE8; };

extern "C" s32 ui__maskWordAt0xE8With0x1(Obj *arg0) {
    return arg0->unkE8 & 1;
}

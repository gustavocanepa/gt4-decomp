#include "types.h"

struct Obj { char pad[0x4C]; s32 unk4C; };

extern "C" s32 race__maskWordAt0x4CWith0x1(Obj *arg0) {
    return arg0->unk4C & 1;
}

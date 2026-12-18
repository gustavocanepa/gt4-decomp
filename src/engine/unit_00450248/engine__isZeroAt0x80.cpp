#include "types.h"

struct Obj { char pad[0x80]; s32 unk80; };

extern "C" s32 engine__isZeroAt0x80(Obj *arg0) {
    return arg0->unk80 == 0;
}

#include "types.h"

struct Obj { char pad[0x40]; f32 unk40; };

extern "C" f32 race__readFloatAt0x40_0041B9D8(Obj *object) {
    return object->unk40;
}

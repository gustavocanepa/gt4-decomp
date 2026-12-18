#include "types.h"

struct Obj { char pad[0x40]; f32 unk40; };

extern "C" f32 engine__readFloatAt0x40_0044F950(Obj *object) {
    return object->unk40;
}

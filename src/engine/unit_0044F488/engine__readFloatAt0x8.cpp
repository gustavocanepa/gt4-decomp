#include "types.h"

struct Obj { char pad[0x8]; f32 unk8; };

extern "C" f32 engine__readFloatAt0x8(Obj *object) {
    return object->unk8;
}

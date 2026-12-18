#include "types.h"

struct Obj { char pad[0x20]; f32 unk20; };

extern "C" f32 engine__readFloatAt0x20(Obj *object) {
    return object->unk20;
}

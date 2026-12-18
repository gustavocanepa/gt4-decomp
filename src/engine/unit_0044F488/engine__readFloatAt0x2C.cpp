#include "types.h"

struct Obj { char pad[0x2C]; f32 unk2C; };

extern "C" f32 engine__readFloatAt0x2C(Obj *object) {
    return object->unk2C;
}

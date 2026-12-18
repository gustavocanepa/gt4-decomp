#include "types.h"

struct Obj { char pad[0x4C]; f32 unk4C; };

extern "C" f32 engine__readFloatAt0x4C(Obj *object) {
    return object->unk4C;
}

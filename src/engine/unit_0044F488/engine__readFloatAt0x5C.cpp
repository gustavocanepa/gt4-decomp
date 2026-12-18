#include "types.h"

struct Obj { char pad[0x5C]; f32 unk5C; };

extern "C" f32 engine__readFloatAt0x5C(Obj *object) {
    return object->unk5C;
}

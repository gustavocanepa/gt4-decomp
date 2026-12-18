#include "types.h"

struct Obj { char pad[0x9C]; f32 unk9C; };

extern "C" f32 engine__readFloatAt0x9C(Obj *object) {
    return object->unk9C;
}

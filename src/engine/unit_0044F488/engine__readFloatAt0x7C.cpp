#include "types.h"

struct Obj { char pad[0x7C]; f32 unk7C; };

extern "C" f32 engine__readFloatAt0x7C(Obj *object) {
    return object->unk7C;
}

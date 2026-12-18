#include "types.h"

struct Obj { char pad[0x6C]; f32 unk6C; };

extern "C" f32 engine__readFloatAt0x6C(Obj *object) {
    return object->unk6C;
}

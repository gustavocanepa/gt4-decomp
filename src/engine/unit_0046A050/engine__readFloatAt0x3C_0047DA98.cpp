#include "types.h"

struct Obj { char pad[0x3C]; f32 unk3C; };

extern "C" f32 engine__readFloatAt0x3C_0047DA98(Obj *object) {
    return object->unk3C;
}

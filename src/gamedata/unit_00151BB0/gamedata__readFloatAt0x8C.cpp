#include "types.h"

struct Obj { char pad[0x8C]; f32 unk8C; };

extern "C" f32 gamedata__readFloatAt0x8C(Obj *object) {
    return object->unk8C;
}

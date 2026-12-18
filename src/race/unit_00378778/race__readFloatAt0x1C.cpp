#include "types.h"

struct Obj { char pad[0x1C]; f32 unk1C; };

extern "C" f32 race__readFloatAt0x1C(Obj *object) {
    return object->unk1C;
}

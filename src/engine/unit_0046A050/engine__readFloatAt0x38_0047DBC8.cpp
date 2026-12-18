#include "types.h"

struct Obj { char pad[0x38]; f32 unk38; };

extern "C" f32 engine__readFloatAt0x38_0047DBC8(Obj *object) {
    return object->unk38;
}

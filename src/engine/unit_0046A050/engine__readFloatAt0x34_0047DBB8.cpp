#include "types.h"

struct Obj { char pad[0x34]; f32 unk34; };

extern "C" f32 engine__readFloatAt0x34_0047DBB8(Obj *object) {
    return object->unk34;
}

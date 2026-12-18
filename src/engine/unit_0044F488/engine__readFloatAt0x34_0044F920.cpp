#include "types.h"

struct Obj { char pad[0x34]; f32 unk34; };

extern "C" f32 engine__readFloatAt0x34_0044F920(Obj *object) {
    return object->unk34;
}

#include "types.h"

struct Obj { char pad[0x28]; f32 unk28; };

extern "C" f32 engine__readFloatAt0x28(Obj *object) {
    return object->unk28;
}

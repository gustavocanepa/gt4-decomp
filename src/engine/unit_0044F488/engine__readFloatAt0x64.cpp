#include "types.h"

struct Obj { char pad[0x64]; f32 unk64; };

extern "C" f32 engine__readFloatAt0x64(Obj *object) {
    return object->unk64;
}

#include "types.h"

struct Obj { char pad[0x80]; f32 unk80; };

extern "C" f32 engine__readFloatAt0x80(Obj *object) {
    return object->unk80;
}

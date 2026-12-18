#include "types.h"

struct Obj { char pad[0x84]; f32 unk84; };

extern "C" f32 engine__readFloatAt0x84(Obj *object) {
    return object->unk84;
}

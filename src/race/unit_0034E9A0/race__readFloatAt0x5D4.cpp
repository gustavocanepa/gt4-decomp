#include "types.h"

struct Obj { char pad[0x5D4]; f32 unk5D4; };

extern "C" f32 race__readFloatAt0x5D4(Obj *object) {
    return object->unk5D4;
}

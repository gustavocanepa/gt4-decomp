#include "types.h"

struct Obj { char pad[0x4]; f32 unk4; };

extern "C" f32 ui__readFloatAt0x4(Obj *object) {
    return object->unk4;
}

#include "types.h"

struct Obj { char pad[0x14]; f32 unk14; };

extern "C" f32 engine__readFloatAt0x14(Obj *object) {
    return object->unk14;
}

#include "types.h"

struct Obj { char pad[0x18]; f32 unk18; };

extern "C" f32 engine__readFloatAt0x18(Obj *object) {
    return object->unk18;
}

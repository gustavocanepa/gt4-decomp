#include "types.h"

struct Obj { char pad[0x30]; f32 unk30; };

extern "C" f32 engine__readFloatAt0x30(Obj *object) {
    return object->unk30;
}

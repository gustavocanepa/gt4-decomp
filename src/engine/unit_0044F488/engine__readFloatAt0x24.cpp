#include "types.h"

struct Obj { char pad[0x24]; f32 unk24; };

extern "C" f32 engine__readFloatAt0x24(Obj *object) {
    return object->unk24;
}

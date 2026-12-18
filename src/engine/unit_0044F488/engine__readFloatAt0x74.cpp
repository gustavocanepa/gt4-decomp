#include "types.h"

struct Obj { char pad[0x74]; f32 unk74; };

extern "C" f32 engine__readFloatAt0x74(Obj *object) {
    return object->unk74;
}

#include "types.h"

struct Obj { char pad[0x94]; f32 unk94; };

extern "C" f32 engine__readFloatAt0x94(Obj *object) {
    return object->unk94;
}

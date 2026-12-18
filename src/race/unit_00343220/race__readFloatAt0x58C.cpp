#include "types.h"

struct Obj { char pad[0x58C]; f32 unk58C; };

extern "C" f32 race__readFloatAt0x58C(Obj *object) {
    return object->unk58C;
}

#include "types.h"

struct Obj { char pad[0x5E0]; f32 unk5E0; };

extern "C" f32 race__readFloatAt0x5E0(Obj *object) {
    return object->unk5E0;
}

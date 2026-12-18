#include "types.h"

struct Obj { char pad[0x5D0]; f32 unk5D0; };

extern "C" f32 race__readFloatAt0x5D0(Obj *object) {
    return object->unk5D0;
}

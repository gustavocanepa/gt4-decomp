#include "types.h"

struct Obj { char pad[0x788]; f32 unk788; };

extern "C" f32 race__readFloatAt0x788(Obj *object) {
    return object->unk788;
}

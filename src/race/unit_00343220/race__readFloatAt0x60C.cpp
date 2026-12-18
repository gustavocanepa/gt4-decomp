#include "types.h"

struct Obj_003446B0 { char pad[0x60C]; f32 unk60C; };

extern "C" f32 race__readFloatAt0x60C(Obj_003446B0 *object) {
    return object->unk60C;
}

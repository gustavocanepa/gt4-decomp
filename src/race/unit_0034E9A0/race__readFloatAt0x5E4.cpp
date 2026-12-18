#include "types.h"

struct Obj_00354EA8 { char pad[0x5E4]; f32 unk5E4; };

extern "C" f32 race__readFloatAt0x5E4(Obj_00354EA8 *object) {
    return object->unk5E4;
}

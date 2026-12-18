#include "types.h"

struct Obj_0040CD10 { char pad[0x56C]; f32 unk56C; };

extern "C" f32 race__readFloatAt0x56C(Obj_0040CD10 *object) {
    return object->unk56C;
}

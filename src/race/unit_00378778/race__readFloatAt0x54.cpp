#include "types.h"

struct Obj_00385820 { char pad[0x54]; f32 unk54; };

extern "C" f32 race__readFloatAt0x54(Obj_00385820 *object) {
    return object->unk54;
}

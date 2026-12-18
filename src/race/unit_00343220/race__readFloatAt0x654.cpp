#include "types.h"

struct Obj { char pad[0x654]; f32 unk654; };

extern "C" f32 race__readFloatAt0x654(Obj *object) {
    return object->unk654;
}

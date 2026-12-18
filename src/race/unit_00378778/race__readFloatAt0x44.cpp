#include "types.h"

struct Obj { char pad[0x44]; f32 unk44; };

extern "C" f32 race__readFloatAt0x44(Obj *object) {
    return object->unk44;
}

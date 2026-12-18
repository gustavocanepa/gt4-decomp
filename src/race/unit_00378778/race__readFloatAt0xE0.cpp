#include "types.h"

struct Obj { char pad[0xE0]; f32 unkE0; };

extern "C" f32 race__readFloatAt0xE0(Obj *object) {
    return object->unkE0;
}

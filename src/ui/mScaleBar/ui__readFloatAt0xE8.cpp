#include "types.h"

struct Obj { char pad[0xE8]; f32 unkE8; };

extern "C" f32 ui__readFloatAt0xE8(Obj *object) {
    return object->unkE8;
}

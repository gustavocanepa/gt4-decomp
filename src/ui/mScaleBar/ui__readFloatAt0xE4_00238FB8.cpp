#include "types.h"

struct Obj { char pad[0xE4]; f32 unkE4; };

extern "C" f32 ui__readFloatAt0xE4_00238FB8(Obj *object) {
    return object->unkE4;
}

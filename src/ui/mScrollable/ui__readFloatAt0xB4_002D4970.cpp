#include "types.h"

struct Obj { char pad[0xB4]; f32 unkB4; };

extern "C" f32 ui__readFloatAt0xB4_002D4970(Obj *object) {
    return object->unkB4;
}

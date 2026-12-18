#include "types.h"

struct Obj { char pad[0xB8]; f32 unkB8; };

extern "C" f32 ui__readFloatAt0xB8_002D4980(Obj *object) {
    return object->unkB8;
}

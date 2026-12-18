#include "types.h"

struct Obj { char pad[0xC8]; f32 unkC8; };

extern "C" f32 ui__readFloatAt0xC8_002B85A0(Obj *object) {
    return object->unkC8;
}

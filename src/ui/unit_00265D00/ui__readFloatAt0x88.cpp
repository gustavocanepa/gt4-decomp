#include "types.h"

struct Obj { char pad[0x88]; f32 unk88; };

extern "C" f32 ui__readFloatAt0x88(Obj *object) {
    return object->unk88;
}

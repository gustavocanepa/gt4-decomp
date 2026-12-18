#include "types.h"

struct Obj { char pad[0xC4]; f32 unkC4; };

extern "C" f32 ui__readFloatAt0xC4_00239018(Obj *object) {
    return object->unkC4;
}

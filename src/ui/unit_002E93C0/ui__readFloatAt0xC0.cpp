#include "types.h"

struct Obj { char pad[0xC0]; f32 unkC0; };

extern "C" f32 ui__readFloatAt0xC0(Obj *object) {
    return object->unkC0;
}

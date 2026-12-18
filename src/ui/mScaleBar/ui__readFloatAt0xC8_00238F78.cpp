#include "types.h"

struct Obj { char pad[0xC8]; f32 unkC8; };

extern "C" f32 ui__readFloatAt0xC8_00238F78(Obj *object) {
    return object->unkC8;
}

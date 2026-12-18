#include "types.h"

struct Obj { char pad[0x28]; f32 unk28; };

extern "C" f32 ui__readFloatAt0x28_0027B3F0(Obj *object) {
    return object->unk28;
}

#include "types.h"

struct Obj { char pad[0x24]; f32 unk24; };

extern "C" f32 ui__readFloatAt0x24_0027B3E0(Obj *object) {
    return object->unk24;
}

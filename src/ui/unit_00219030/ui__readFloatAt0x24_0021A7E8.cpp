#include "types.h"

struct Obj { char pad[0x24]; f32 unk24; };

extern "C" f32 ui__readFloatAt0x24_0021A7E8(Obj *object) {
    return object->unk24;
}

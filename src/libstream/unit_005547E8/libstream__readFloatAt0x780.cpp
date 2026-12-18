#include "types.h"

struct Obj { char pad[0x780]; f32 unk780; };

extern "C" f32 libstream__readFloatAt0x780(Obj *object) {
    return object->unk780;
}

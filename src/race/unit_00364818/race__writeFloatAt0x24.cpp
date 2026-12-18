#include "types.h"

struct Obj { char pad[0x24]; f32 unk24; };

extern "C" void race__writeFloatAt0x24(Obj *object, f32 value) {
    object->unk24 = value;
}

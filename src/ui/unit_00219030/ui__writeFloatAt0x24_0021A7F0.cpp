#include "types.h"

struct Obj { char pad[0x24]; f32 unk24; };

extern "C" void ui__writeFloatAt0x24_0021A7F0(Obj *object, f32 value) {
    object->unk24 = value;
}

#include "types.h"

struct S { char pad[0x40]; f32 unk40; };

extern "C" void engine__writeFloatAt0x40_0047DAA0(S *object, f32 value) {
    object->unk40 = value;
}

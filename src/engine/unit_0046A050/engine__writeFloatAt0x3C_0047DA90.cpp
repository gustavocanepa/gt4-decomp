#include "types.h"

struct S { char pad[0x3C]; f32 unk3C; };

extern "C" void engine__writeFloatAt0x3C_0047DA90(S *object, f32 value) {
    object->unk3C = value;
}

#include "types.h"

struct S { char pad[0x5C]; f32 unk5C; };

extern "C" void engine__writeFloatAt0x5C_004513E0(S *object, f32 value) {
    object->unk5C = value;
}

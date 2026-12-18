#include "types.h"

struct S { char pad[0x34]; f32 unk34; };

extern "C" void engine__writeFloatAt0x34_0047DBB0(S *object, f32 value) {
    object->unk34 = value;
}

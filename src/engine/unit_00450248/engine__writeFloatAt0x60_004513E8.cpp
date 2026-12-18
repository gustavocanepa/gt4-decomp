#include "types.h"

struct S { char pad[0x60]; f32 unk60; };

extern "C" void engine__writeFloatAt0x60_004513E8(S *object, f32 value) {
    object->unk60 = value;
}

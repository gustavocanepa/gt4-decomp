#include "types.h"

struct S { char pad[0x38]; f32 unk38; };

extern "C" void engine__writeFloatAt0x38_0047DBC0(S *object, f32 value) {
    object->unk38 = value;
}

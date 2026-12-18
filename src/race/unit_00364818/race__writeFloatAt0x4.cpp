#include "types.h"

struct S { char pad[0x4]; f32 unk4; };

extern "C" void race__writeFloatAt0x4(S *object, f32 value) {
    object->unk4 = value;
}

#include "types.h"

struct S { char pad[0xD8]; f32 unkD8; };

extern "C" void ui__writeFloatAt0xD8(S *object, f32 value) {
    object->unkD8 = value;
}

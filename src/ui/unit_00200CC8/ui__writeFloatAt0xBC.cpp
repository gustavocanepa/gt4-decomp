#include "types.h"

struct S { char pad[0xBC]; f32 unkBC; };

extern "C" void ui__writeFloatAt0xBC(S *object, f32 value) {
    object->unkBC = value;
}

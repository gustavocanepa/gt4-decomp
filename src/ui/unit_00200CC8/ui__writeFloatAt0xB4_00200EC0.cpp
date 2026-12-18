#include "types.h"

struct S_00200EC0 { char pad[0xB4]; f32 unkB4; };

extern "C" void ui__writeFloatAt0xB4_00200EC0(S_00200EC0 *object, f32 value) {
    object->unkB4 = value;
}

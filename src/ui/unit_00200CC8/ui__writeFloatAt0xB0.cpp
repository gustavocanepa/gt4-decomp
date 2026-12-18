#include "types.h"

struct S_00200EB0 { char pad[0xB0]; f32 unkB0; };

extern "C" void ui__writeFloatAt0xB0(S_00200EB0 *object, f32 value) {
    object->unkB0 = value;
}

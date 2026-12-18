#include "types.h"

struct S_0027B3F8 { char pad[0x28]; f32 unk28; };

extern "C" void ui__writeFloatAt0x28(S_0027B3F8 *object, f32 value) {
    object->unk28 = value;
}

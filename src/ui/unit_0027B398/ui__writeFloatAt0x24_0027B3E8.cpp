#include "types.h"

struct S_0027B3E8 { char pad[0x24]; f32 unk24; };

extern "C" void ui__writeFloatAt0x24_0027B3E8(S_0027B3E8 *object, f32 value) {
    object->unk24 = value;
}

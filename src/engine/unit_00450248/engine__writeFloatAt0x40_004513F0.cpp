#include "types.h"

struct S_004513F0 { char pad[0x40]; f32 unk40; };

extern "C" void engine__writeFloatAt0x40_004513F0(S_004513F0 *object, f32 value) {
    object->unk40 = value;
}

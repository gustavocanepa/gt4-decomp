#include "types.h"

struct S { char pad[0x44]; f32 unk44; };

extern "C" void engine__writeFloatAt0x44_004513F8(S *object, f32 value) {
    object->unk44 = value;
}

#include "types.h"

struct S { char pad[0x10]; f32 unk10; };

extern "C" void adhoc__writeFloatAt0x10(S *object, f32 value) {
    object->unk10 = value;
}
